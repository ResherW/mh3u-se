//
//  MH3UCoreBridge.mm
//  Objective-C++ bridge between the SwiftUI app and the C++ save editor core.
//

#import "MH3UCoreBridge.h"

// The original core uses a BYTE_SIZE macro; avoid a collision with <mach/vm_param.h>.
#undef BYTE_SIZE
#include "mh3u_ds.hpp"
#include "mh3u_se.hpp"

#include <cstring>
#include <memory>
#include <string>

#include <unistd.h>

static NSString *const MH3UCoreErrorDomain = @"top.resher.mh3u-save-editor.core";

typedef NS_ENUM(NSInteger, MH3UCoreErrorCode) {
    MH3UCoreErrorFileMissing = 1,
    MH3UCoreErrorInvalidSave = 2,
    MH3UCoreErrorWriteFailed = 3,
    MH3UCoreErrorDataMissing = 4,
    MH3UCoreErrorInvalidSnapshot = 5,
};

static void MH3USetError(NSError **error, MH3UCoreErrorCode code, NSString *description)
{
    if (error != NULL) {
        *error = [NSError errorWithDomain:MH3UCoreErrorDomain
                                     code:code
                                 userInfo:@{ NSLocalizedDescriptionKey: description }];
    }
}

static NSString *MH3UStringFromUtf8(const std::string &value)
{
    NSString *string = [[NSString alloc] initWithBytes:value.data()
                                                length:value.size()
                                              encoding:NSUTF8StringEncoding];
    return string ?: @"";
}

static NSArray<MH3UDatasetEntry *> *MH3UEntriesFromDataset(const dataset_t *dataset)
{
    if (dataset == NULL) {
        return @[];
    }
    NSMutableArray<MH3UDatasetEntry *> *entries =
        [NSMutableArray arrayWithCapacity:dataset->size()];
    for (const dataitem_t &item : *dataset) {
        [entries addObject:[[MH3UDatasetEntry alloc] initWithIdentifier:item.count
                                                                    name:MH3UStringFromUtf8(item.identifier)]];
    }
    return entries;
}

static NSString *MH3UResolveDataRoot(void)
{
    NSMutableArray<NSString *> *candidates = [NSMutableArray array];
    NSString *envRoot = NSProcessInfo.processInfo.environment[@"MH3U_DATA_ROOT"];
    if (envRoot.length > 0) {
        [candidates addObject:envRoot];
    }
    NSString *resourcePath = NSBundle.mainBundle.resourcePath;
    if (resourcePath.length > 0) {
        [candidates addObject:resourcePath];
    }
    NSString *executableDirectory = [NSBundle.mainBundle.executablePath stringByDeletingLastPathComponent];
    if (executableDirectory.length > 0) {
        [candidates addObject:executableDirectory];
        [candidates addObject:[executableDirectory stringByAppendingPathComponent:@"../Resources"]];
    }
    [candidates addObject:NSFileManager.defaultManager.currentDirectoryPath];

    NSFileManager *fileManager = NSFileManager.defaultManager;
    for (NSString *candidate in candidates) {
        NSString *root = candidate.stringByStandardizingPath;
        NSString *probe = [root stringByAppendingPathComponent:@"data/zh/items.txt"];
        if ([fileManager fileExistsAtPath:probe]) {
            return root;
        }
    }
    return nil;
}

@implementation MH3UDatasetEntry

- (instancetype)initWithIdentifier:(uint32_t)identifier name:(NSString *)name
{
    self = [super init];
    if (self) {
        _identifier = identifier;
        _name = [name copy];
    }
    return self;
}

@end

@interface MH3UDatasets ()
@property (nonatomic, readwrite) MH3UDataLanguage language;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *faces;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *hairs;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *sexs;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *voices;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *items;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *skills;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *jewels;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *equipmentTypes;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *chestArmors;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *armsArmors;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *waistArmors;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *legsArmors;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *headArmors;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *charms;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *gsWeapons;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *snsWeapons;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *hWeapons;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *lWeapons;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *hbgWeapons;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *lbgWeapons;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *lsWeapons;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *saWeapons;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *glWeapons;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *bowWeapons;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *dbWeapons;
@property (nonatomic, copy, readwrite) NSArray<MH3UDatasetEntry *> *hhWeapons;
@end

@implementation MH3UDatasets

+ (nullable instancetype)loadLanguage:(MH3UDataLanguage)language error:(NSError **)error
{
    NSString *root = MH3UResolveDataRoot();
    if (root == nil) {
        MH3USetError(error, MH3UCoreErrorDataMissing,
                     @"找不到游戏数据目录 data/（应包含 zh、en、fr 数据表）。");
        return nil;
    }

    NSString *previousDirectory = NSFileManager.defaultManager.currentDirectoryPath;
    if (![NSFileManager.defaultManager changeCurrentDirectoryPath:root]) {
        MH3USetError(error, MH3UCoreErrorDataMissing,
                     [NSString stringWithFormat:@"无法进入数据目录：%@", root]);
        return nil;
    }

    const lang_t targetLanguage = static_cast<lang_t>(language);
    if (MH3U_DS::lang() != targetLanguage) {
        MH3U_DS::readData(targetLanguage);
    }
    [NSFileManager.defaultManager changeCurrentDirectoryPath:previousDirectory];

    if (MH3U_DS::items() == NULL || MH3U_DS::items()->empty()) {
        MH3USetError(error, MH3UCoreErrorDataMissing,
                     @"无法加载游戏数据表，请确认 data/zh、data/en、data/fr 文件完整。");
        return nil;
    }

    MH3UDatasets *datasets = [[MH3UDatasets alloc] init];
    datasets.language = language;
    datasets.faces = MH3UEntriesFromDataset(MH3U_DS::faces());
    datasets.hairs = MH3UEntriesFromDataset(MH3U_DS::hairs());
    datasets.sexs = MH3UEntriesFromDataset(MH3U_DS::sexs());
    datasets.voices = MH3UEntriesFromDataset(MH3U_DS::voices());
    datasets.items = MH3UEntriesFromDataset(MH3U_DS::items());
    datasets.skills = MH3UEntriesFromDataset(MH3U_DS::skills());
    datasets.jewels = MH3UEntriesFromDataset(MH3U_DS::jewels());
    datasets.equipmentTypes = MH3UEntriesFromDataset(MH3U_DS::equipmentTypes());
    datasets.chestArmors = MH3UEntriesFromDataset(MH3U_DS::chestArmors());
    datasets.armsArmors = MH3UEntriesFromDataset(MH3U_DS::armsArmors());
    datasets.waistArmors = MH3UEntriesFromDataset(MH3U_DS::waistArmors());
    datasets.legsArmors = MH3UEntriesFromDataset(MH3U_DS::legsArmors());
    datasets.headArmors = MH3UEntriesFromDataset(MH3U_DS::headArmors());
    datasets.charms = MH3UEntriesFromDataset(MH3U_DS::charms());
    datasets.gsWeapons = MH3UEntriesFromDataset(MH3U_DS::gsWeapons());
    datasets.snsWeapons = MH3UEntriesFromDataset(MH3U_DS::snsWeapons());
    datasets.hWeapons = MH3UEntriesFromDataset(MH3U_DS::hWeapons());
    datasets.lWeapons = MH3UEntriesFromDataset(MH3U_DS::lWeapons());
    datasets.hbgWeapons = MH3UEntriesFromDataset(MH3U_DS::hbgWeapons());
    datasets.lbgWeapons = MH3UEntriesFromDataset(MH3U_DS::lbgWeapons());
    datasets.lsWeapons = MH3UEntriesFromDataset(MH3U_DS::lsWeapons());
    datasets.saWeapons = MH3UEntriesFromDataset(MH3U_DS::saWeapons());
    datasets.glWeapons = MH3UEntriesFromDataset(MH3U_DS::glWeapons());
    datasets.bowWeapons = MH3UEntriesFromDataset(MH3U_DS::bowWeapons());
    datasets.dbWeapons = MH3UEntriesFromDataset(MH3U_DS::dbWeapons());
    datasets.hhWeapons = MH3UEntriesFromDataset(MH3U_DS::hhWeapons());
    return datasets;
}

@end

@implementation MH3UItemSlot

- (id)copyWithZone:(NSZone *)zone
{
    MH3UItemSlot *copy = [[[self class] allocWithZone:zone] init];
    copy.itemID = self.itemID;
    copy.count = self.count;
    return copy;
}

@end

@implementation MH3UEquipmentSlot

- (instancetype)init
{
    self = [super init];
    if (self) {
        _bytes = [NSMutableData dataWithLength:EQUIPMENT_SIZE];
    }
    return self;
}

- (id)copyWithZone:(NSZone *)zone
{
    MH3UEquipmentSlot *copy = [[[self class] allocWithZone:zone] init];
    copy.bytes = [self.bytes copy];
    return copy;
}

@end

@implementation MH3USaveSnapshot
@end

@interface MH3USaveDocument () {
    std::unique_ptr<MH3U_SE> _editor;
}
@property (nonatomic, copy, readwrite) NSString *path;
@property (nonatomic, readwrite, getter=isLoaded) BOOL loaded;
@end

@implementation MH3USaveDocument

+ (nullable instancetype)loadFromFile:(NSString *)path error:(NSError **)error
{
    NSFileManager *fileManager = NSFileManager.defaultManager;
    BOOL isDirectory = NO;
    if (![fileManager fileExistsAtPath:path isDirectory:&isDirectory] || isDirectory) {
        MH3USetError(error, MH3UCoreErrorFileMissing,
                     @"找不到存档文件，请确认路径是否正确。");
        return nil;
    }

    NSNumber *fileSize = nil;
    if ([fileManager attributesOfItemAtPath:path error:NULL]) {
        fileSize = [fileManager attributesOfItemAtPath:path error:NULL][NSFileSize];
    }
    if (fileSize != nil && fileSize.unsignedLongLongValue < SAVEFILE_SIZE) {
        MH3USetError(error, MH3UCoreErrorInvalidSave,
                     @"无法读取存档文件，请确认文件为有效的 MH3U 存档（大小至少 35328 字节）。");
        return nil;
    }

    auto editor = std::make_unique<MH3U_SE>();
    if (!editor->load(std::string(path.fileSystemRepresentation)) || !editor->loaded() || editor->savedata == NULL) {
        MH3USetError(error, MH3UCoreErrorInvalidSave,
                     @"无法读取存档文件，请确认文件为有效的 MH3U 存档（大小至少 35328 字节）。");
        return nil;
    }

    MH3USaveDocument *document = [[MH3USaveDocument alloc] init];
    document->_editor = std::move(editor);
    document.path = path;
    document.loaded = YES;
    return document;
}

- (MH3USaveSnapshot *)snapshot
{
    MH3USaveSnapshot *snapshot = [[MH3USaveSnapshot alloc] init];
    if (_editor == nullptr || _editor->savedata == NULL) {
        snapshot.nameData = [NSMutableData dataWithLength:NAME_SIZE];
        snapshot.inventory = @[];
        snapshot.pouch = @[];
        snapshot.chest = @[];
        snapshot.box = @[];
        return snapshot;
    }

    const save_t *save = _editor->savedata;
    snapshot.sex = save->sex;
    snapshot.face = save->face;
    snapshot.hair = save->hair;
    snapshot.voice = save->voice;
    snapshot.nameData = [NSData dataWithBytes:save->name length:NAME_SIZE];
    snapshot.money = save->money;
    snapshot.mogapoint = save->mogapoint;

    NSMutableArray<NSArray<MH3UItemSlot *> *> *inventory = [NSMutableArray arrayWithCapacity:3];
    for (uint32_t i = 0; i < 3; i++) {
        NSMutableArray<MH3UItemSlot *> *page = [NSMutableArray arrayWithCapacity:8];
        for (uint32_t j = 0; j < 8; j++) {
            MH3UItemSlot *slot = [[MH3UItemSlot alloc] init];
            slot.itemID = save->inventory[i][j].id;
            slot.count = save->inventory[i][j].count;
            [page addObject:slot];
        }
        [inventory addObject:page];
    }
    snapshot.inventory = inventory;

    NSMutableArray<NSArray<MH3UItemSlot *> *> *pouch = [NSMutableArray arrayWithCapacity:4];
    for (uint32_t i = 0; i < 4; i++) {
        NSMutableArray<MH3UItemSlot *> *page = [NSMutableArray arrayWithCapacity:8];
        for (uint32_t j = 0; j < 8; j++) {
            MH3UItemSlot *slot = [[MH3UItemSlot alloc] init];
            slot.itemID = save->pouch[i][j].id;
            slot.count = save->pouch[i][j].count;
            [page addObject:slot];
        }
        [pouch addObject:page];
    }
    snapshot.pouch = pouch;

    NSMutableArray<NSArray<MH3UItemSlot *> *> *chest = [NSMutableArray arrayWithCapacity:10];
    for (uint32_t i = 0; i < 10; i++) {
        NSMutableArray<MH3UItemSlot *> *page = [NSMutableArray arrayWithCapacity:100];
        for (uint32_t j = 0; j < 100; j++) {
            MH3UItemSlot *slot = [[MH3UItemSlot alloc] init];
            slot.itemID = save->chest[i][j].id;
            slot.count = save->chest[i][j].count;
            [page addObject:slot];
        }
        [chest addObject:page];
    }
    snapshot.chest = chest;

    NSMutableArray<NSArray<MH3UEquipmentSlot *> *> *box = [NSMutableArray arrayWithCapacity:10];
    for (uint32_t i = 0; i < 10; i++) {
        NSMutableArray<MH3UEquipmentSlot *> *page = [NSMutableArray arrayWithCapacity:100];
        for (uint32_t j = 0; j < 100; j++) {
            MH3UEquipmentSlot *slot = [[MH3UEquipmentSlot alloc] init];
            slot.bytes = [NSData dataWithBytes:save->box[i][j] length:EQUIPMENT_SIZE];
            [page addObject:slot];
        }
        [box addObject:page];
    }
    snapshot.box = box;

    return snapshot;
}

- (BOOL)writeSnapshot:(MH3USaveSnapshot *)snapshot toFile:(NSString *)path error:(NSError **)error
{
    if (_editor == nullptr || !_editor->loaded() || _editor->savedata == NULL) {
        MH3USetError(error, MH3UCoreErrorInvalidSave, @"尚未读取存档文件。");
        return NO;
    }

    if (snapshot.inventory.count != 3 ||
        snapshot.pouch.count != 4 ||
        snapshot.chest.count != 10 ||
        snapshot.box.count != 10) {
        MH3USetError(error, MH3UCoreErrorInvalidSnapshot, @"存档数据结构不完整。");
        return NO;
    }
    for (NSArray<MH3UItemSlot *> *page in snapshot.inventory) {
        if (page.count != 8) {
            MH3USetError(error, MH3UCoreErrorInvalidSnapshot, @"剑士背包数据不完整。");
            return NO;
        }
    }
    for (NSArray<MH3UItemSlot *> *page in snapshot.pouch) {
        if (page.count != 8) {
            MH3USetError(error, MH3UCoreErrorInvalidSnapshot, @"枪手背包数据不完整。");
            return NO;
        }
    }
    for (NSArray<MH3UItemSlot *> *page in snapshot.chest) {
        if (page.count != 100) {
            MH3USetError(error, MH3UCoreErrorInvalidSnapshot, @"物品箱数据不完整。");
            return NO;
        }
    }
    for (NSArray<MH3UEquipmentSlot *> *page in snapshot.box) {
        if (page.count != 100) {
            MH3USetError(error, MH3UCoreErrorInvalidSnapshot, @"装备箱数据不完整。");
            return NO;
        }
        for (MH3UEquipmentSlot *slot in page) {
            if (slot.bytes.length != EQUIPMENT_SIZE) {
                MH3USetError(error, MH3UCoreErrorInvalidSnapshot, @"装备数据必须为 16 字节。");
                return NO;
            }
        }
    }

    save_t *save = _editor->savedata;
    save->sex = snapshot.sex;
    save->face = snapshot.face;
    save->hair = snapshot.hair;
    save->voice = snapshot.voice;
    memset(save->name, 0, NAME_SIZE);
    const NSUInteger nameLength = MIN(snapshot.nameData.length, (NSUInteger)NAME_SIZE);
    if (nameLength > 0) {
        [snapshot.nameData getBytes:save->name length:nameLength];
    }
    save->money = snapshot.money;
    save->mogapoint = snapshot.mogapoint;

    for (uint32_t i = 0; i < 3; i++) {
        NSArray<MH3UItemSlot *> *page = snapshot.inventory[i];
        for (uint32_t j = 0; j < 8; j++) {
            MH3UItemSlot *slot = page[j];
            save->inventory[i][j].id = slot.itemID;
            save->inventory[i][j].count = slot.count;
        }
    }
    for (uint32_t i = 0; i < 4; i++) {
        NSArray<MH3UItemSlot *> *page = snapshot.pouch[i];
        for (uint32_t j = 0; j < 8; j++) {
            MH3UItemSlot *slot = page[j];
            save->pouch[i][j].id = slot.itemID;
            save->pouch[i][j].count = slot.count;
        }
    }
    for (uint32_t i = 0; i < 10; i++) {
        NSArray<MH3UItemSlot *> *page = snapshot.chest[i];
        for (uint32_t j = 0; j < 100; j++) {
            MH3UItemSlot *slot = page[j];
            save->chest[i][j].id = slot.itemID;
            save->chest[i][j].count = slot.count;
        }
    }
    for (uint32_t i = 0; i < 10; i++) {
        NSArray<MH3UEquipmentSlot *> *page = snapshot.box[i];
        for (uint32_t j = 0; j < 100; j++) {
            MH3UEquipmentSlot *slot = page[j];
            [slot.bytes getBytes:save->box[i][j] length:EQUIPMENT_SIZE];
        }
    }

    if (!_editor->save(std::string(path.fileSystemRepresentation))) {
        MH3USetError(error, MH3UCoreErrorWriteFailed,
                     @"无法写入存档文件，请检查目标路径是否可写。");
        return NO;
    }

    self.path = path;
    return YES;
}

@end
