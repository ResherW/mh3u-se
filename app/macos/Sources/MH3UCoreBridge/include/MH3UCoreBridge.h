//
//  MH3UCoreBridge.h
//  Objective-C interface exposing the C++ MH3U save editor core to SwiftUI.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, MH3UDataLanguage) {
    MH3UDataLanguageEnglish = 1,
    MH3UDataLanguageFrench = 2,
    MH3UDataLanguageChinese = 3,
};

/// One entry of a game data table (1-based identifier, localized name).
@interface MH3UDatasetEntry : NSObject
@property (nonatomic, readonly) uint32_t identifier;
@property (nonatomic, copy, readonly) NSString *name;
- (instancetype)initWithIdentifier:(uint32_t)identifier name:(NSString *)name NS_DESIGNATED_INITIALIZER;
- (instancetype)init NS_UNAVAILABLE;
@end

/// Immutable snapshot of all game data tables for one language.
@interface MH3UDatasets : NSObject

@property (nonatomic, readonly) MH3UDataLanguage language;

@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *faces;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *hairs;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *sexs;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *voices;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *items;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *skills;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *jewels;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *equipmentTypes;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *chestArmors;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *armsArmors;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *waistArmors;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *legsArmors;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *headArmors;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *charms;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *gsWeapons;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *snsWeapons;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *hWeapons;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *lWeapons;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *hbgWeapons;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *lbgWeapons;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *lsWeapons;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *saWeapons;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *glWeapons;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *bowWeapons;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *dbWeapons;
@property (nonatomic, copy, readonly) NSArray<MH3UDatasetEntry *> *hhWeapons;

/// Loads (or switches to) the requested game data language from the bundled data folder.
+ (nullable instancetype)loadLanguage:(MH3UDataLanguage)language error:(NSError **)error
    NS_SWIFT_NAME(load(language:));

@end

/// Mutable item slot used when exchanging a save snapshot with Swift.
@interface MH3UItemSlot : NSObject <NSCopying>
@property (nonatomic) uint16_t itemID;
@property (nonatomic) uint16_t count;
@end

/// Mutable equipment slot (16 raw bytes) used when exchanging a save snapshot with Swift.
@interface MH3UEquipmentSlot : NSObject <NSCopying>
@property (nonatomic, copy) NSData *bytes;
@end

/// Plain-value snapshot of an MH3U character save (user1 / user2 / user3).
@interface MH3USaveSnapshot : NSObject
@property (nonatomic) uint8_t sex;
@property (nonatomic) uint8_t face;
@property (nonatomic) uint8_t hair;
@property (nonatomic) uint8_t voice;
@property (nonatomic, copy) NSData *nameData;
@property (nonatomic) uint32_t money;
@property (nonatomic) uint32_t mogapoint;
@property (nonatomic, copy) NSArray<NSArray<MH3UItemSlot *> *> *inventory;
@property (nonatomic, copy) NSArray<NSArray<MH3UItemSlot *> *> *pouch;
@property (nonatomic, copy) NSArray<NSArray<MH3UItemSlot *> *> *chest;
@property (nonatomic, copy) NSArray<NSArray<MH3UEquipmentSlot *> *> *box;
@end

/// Loaded save file backed by the original C++ MH3U_SE implementation.
@interface MH3USaveDocument : NSObject

@property (nonatomic, copy, readonly) NSString *path;
@property (nonatomic, readonly, getter=isLoaded) BOOL loaded;

/// Loads a 35328-byte MH3U save file.
+ (nullable instancetype)loadFromFile:(NSString *)path error:(NSError **)error
    NS_SWIFT_NAME(load(fromFile:));

/// Returns a snapshot of the currently loaded save data.
- (MH3USaveSnapshot *)snapshot;

/// Writes the given snapshot through the core serializer to the requested path.
- (BOOL)writeSnapshot:(MH3USaveSnapshot *)snapshot toFile:(NSString *)path error:(NSError **)error
    NS_SWIFT_NAME(write(_:toFile:));

@end

NS_ASSUME_NONNULL_END
