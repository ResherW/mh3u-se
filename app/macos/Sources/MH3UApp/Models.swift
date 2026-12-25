import Foundation
import SwiftUI
import MH3UCoreBridge

// MARK: - Application metadata

enum AppInfo {
    static let name = "MH3U 存档编辑器"
    static let nameEn = "MH3U Save Editor"
    static let version = "1.5.0"
    static let versionFull = "1.5.0.0"
    static let description = "《怪物猎人3G HD》存档编辑器简体中文版"

    static let originalAuthor = "gocario"
    static let upstreamURL = URL(string: "https://github.com/gocario/mh3u-se")!
    static let giteaRepoURL = URL(string: "https://gitea.resher.top/Resher/mh3u-se")!
    static let githubRepoURL = URL(string: "https://github.com/ResherW/mh3u-se")!

    static let maintainer = "Resher"
    static let license = "GPL-3.0-or-later"

    static var runningArch: String {
        #if arch(arm64)
        return "ARM64"
        #elseif arch(x86_64)
        return "x86_64"
        #else
        return "unknown"
        #endif
    }

    static let universalArch = "Universal（arm64 + x86_64）"

    static var distribution: AppDistribution { .current }
}

struct AppDistribution {
    let channel: String
    let repoURL: URL

    static let current: AppDistribution = {
        let info = Bundle.main.infoDictionary
        let envChannel = ProcessInfo.processInfo.environment["MH3U_CHANNEL"]
        let raw = (info?["MH3UDistributionChannel"] as? String) ?? envChannel ?? "Gitea"
        let channel = raw.caseInsensitiveCompare("GitHub") == .orderedSame ? "GitHub" : "Gitea"
        let fallback = channel == "GitHub" ? AppInfo.githubRepoURL.absoluteString : AppInfo.giteaRepoURL.absoluteString
        let urlString = (info?["MH3URepositoryURL"] as? String) ?? fallback
        let url = URL(string: urlString) ?? (channel == "GitHub" ? AppInfo.githubRepoURL : AppInfo.giteaRepoURL)
        return AppDistribution(channel: channel, repoURL: url)
    }()

    var editionTitle: String { "\(channel) 版" }
    var repoLabel: String { repoURL.absoluteString.replacingOccurrences(of: "https://", with: "") }
    var otherRepoURL: URL { channel == "GitHub" ? AppInfo.giteaRepoURL : AppInfo.githubRepoURL }
}

// MARK: - Game data language & datasets

enum DataLanguage: Int, CaseIterable, Identifiable {
    case chinese = 3
    case english = 1
    case french = 2

    var id: Int { rawValue }

    var title: String {
        switch self {
        case .chinese: return "简体中文"
        case .english: return "English"
        case .french: return "Français"
        }
    }

    var bridgeValue: MH3UDataLanguage {
        MH3UDataLanguage(rawValue: rawValue) ?? .chinese
    }
}

struct DatasetEntry: Identifiable, Hashable {
    let id: UInt32
    let name: String

    var displayName: String {
        name.isEmpty ? "（空）" : name
    }
}

struct Datasets {
    var language: DataLanguage = .chinese

    var faces: [DatasetEntry] = []
    var hairs: [DatasetEntry] = []
    var sexs: [DatasetEntry] = []
    var voices: [DatasetEntry] = []
    var items: [DatasetEntry] = []
    var skills: [DatasetEntry] = []
    var jewels: [DatasetEntry] = []
    var equipmentTypes: [DatasetEntry] = []
    var chestArmors: [DatasetEntry] = []
    var armsArmors: [DatasetEntry] = []
    var waistArmors: [DatasetEntry] = []
    var legsArmors: [DatasetEntry] = []
    var headArmors: [DatasetEntry] = []
    var charms: [DatasetEntry] = []
    var gsWeapons: [DatasetEntry] = []
    var snsWeapons: [DatasetEntry] = []
    var hWeapons: [DatasetEntry] = []
    var lWeapons: [DatasetEntry] = []
    var hbgWeapons: [DatasetEntry] = []
    var lbgWeapons: [DatasetEntry] = []
    var lsWeapons: [DatasetEntry] = []
    var saWeapons: [DatasetEntry] = []
    var glWeapons: [DatasetEntry] = []
    var bowWeapons: [DatasetEntry] = []
    var dbWeapons: [DatasetEntry] = []
    var hhWeapons: [DatasetEntry] = []

    init() {}

    init(bridge: MH3UDatasets) {
        language = DataLanguage(rawValue: bridge.language.rawValue) ?? .chinese
        faces = bridge.faces.map(Self.entry)
        hairs = bridge.hairs.map(Self.entry)
        sexs = bridge.sexs.map(Self.entry)
        voices = bridge.voices.map(Self.entry)
        items = bridge.items.map(Self.entry)
        skills = bridge.skills.map(Self.entry)
        jewels = bridge.jewels.map(Self.entry)
        equipmentTypes = bridge.equipmentTypes.map(Self.entry)
        chestArmors = bridge.chestArmors.map(Self.entry)
        armsArmors = bridge.armsArmors.map(Self.entry)
        waistArmors = bridge.waistArmors.map(Self.entry)
        legsArmors = bridge.legsArmors.map(Self.entry)
        headArmors = bridge.headArmors.map(Self.entry)
        charms = bridge.charms.map(Self.entry)
        gsWeapons = bridge.gsWeapons.map(Self.entry)
        snsWeapons = bridge.snsWeapons.map(Self.entry)
        hWeapons = bridge.hWeapons.map(Self.entry)
        lWeapons = bridge.lWeapons.map(Self.entry)
        hbgWeapons = bridge.hbgWeapons.map(Self.entry)
        lbgWeapons = bridge.lbgWeapons.map(Self.entry)
        lsWeapons = bridge.lsWeapons.map(Self.entry)
        saWeapons = bridge.saWeapons.map(Self.entry)
        glWeapons = bridge.glWeapons.map(Self.entry)
        bowWeapons = bridge.bowWeapons.map(Self.entry)
        dbWeapons = bridge.dbWeapons.map(Self.entry)
        hhWeapons = bridge.hhWeapons.map(Self.entry)
    }

    private static func entry(_ bridgeEntry: MH3UDatasetEntry) -> DatasetEntry {
        DatasetEntry(id: bridgeEntry.identifier, name: bridgeEntry.name)
    }

    // MARK: Lookups

    static func datasetName(_ list: [DatasetEntry], _ identifier: UInt32) -> String? {
        guard identifier > 0, Int(identifier) <= list.count else { return nil }
        let name = list[Int(identifier) - 1].name
        return name.isEmpty ? nil : name
    }

    func datasetName(_ list: [DatasetEntry], _ identifier: UInt32) -> String? {
        Self.datasetName(list, identifier)
    }

    func itemName(_ identifier: UInt16) -> String? {
        Self.datasetName(items, UInt32(identifier))
    }

    func itemTooltip(_ identifier: UInt16) -> String {
        if identifier == 0 {
            return "（空）"
        }
        let name = itemName(identifier) ?? "未知道具"
        return "道具 ID：\(identifier)\n\(name)"
    }

    /// Returns the dataset matching an MH3U equipment type byte.
    func equipmentDataset(for type: UInt8) -> [DatasetEntry] {
        switch type {
        case 1: return chestArmors
        case 2: return armsArmors
        case 3: return waistArmors
        case 4: return legsArmors
        case 5: return headArmors
        case 6: return charms
        case 7: return gsWeapons
        case 8: return snsWeapons
        case 9: return hWeapons
        case 10: return lWeapons
        case 11: return hbgWeapons
        case 13: return lbgWeapons
        case 14: return lsWeapons
        case 15: return saWeapons
        case 16: return glWeapons
        case 17: return bowWeapons
        case 18: return dbWeapons
        case 19: return hhWeapons
        default: return []
        }
    }

    func equipmentTypeName(_ type: UInt8) -> String? {
        Self.datasetName(equipmentTypes, UInt32(type))
    }

    func equipmentName(_ slot: EquipmentSlot) -> String {
        let type = slot.equipmentType
        if type == 0 {
            return "（空）"
        }
        let typeName = equipmentTypeName(type) ?? "类型 \(type)"
        let identifier = UInt32(slot.identifier)
        let dataset = equipmentDataset(for: type)
        var name: String
        if let found = Self.datasetName(dataset, identifier) {
            name = found
        } else if identifier == 0 {
            name = "（无）"
        } else {
            name = "未知 (#\(identifier))"
        }
        if name.isEmpty {
            name = "（无）"
        }
        return "\(typeName) · \(name)"
    }

    func equipmentTooltip(_ slot: EquipmentSlot) -> String {
        "装备 ID：\(slot.identifier)\n\(equipmentName(slot))"
    }

    static func pickerOptions(_ list: [DatasetEntry], current: UInt32, includeZero: Bool = false) -> [DatasetEntry] {
        var options: [DatasetEntry] = []
        if includeZero {
            options.append(DatasetEntry(id: 0, name: "（无）"))
        }
        options.append(contentsOf: list)
        if !options.contains(where: { $0.id == current }) {
            let name = current == 0 ? "（无）" : "未知 (#\(current))"
            options.insert(DatasetEntry(id: current, name: name), at: 0)
        }
        return options
    }

    static let armorTypeIDs: [UInt32] = [1, 2, 3, 4, 5]
    static let weaponTypeIDs: [UInt32] = [7, 8, 9, 10, 11, 13, 14, 15, 16, 17, 18, 19]
    static let charmTypeIDs: [UInt32] = [6]

    func typePickerOptions(allowed: [UInt32], current: UInt32) -> [DatasetEntry] {
        var options: [DatasetEntry] = []
        for id in allowed {
            if let entry = equipmentTypes.first(where: { $0.id == id }) {
                options.append(entry)
            }
        }
        if !options.contains(where: { $0.id == current }) {
            let name = equipmentTypeName(UInt8(clamping: current)) ?? "类型 \(current)"
            options.insert(DatasetEntry(id: current, name: name), at: 0)
        }
        return options
    }
}

// MARK: - Item & equipment slots

struct ItemSlot: Equatable {
    var id: UInt16 = 0
    var count: UInt16 = 0
}

enum EquipmentKind: Equatable {
    case none
    case armor
    case charm
    case weapon
    case raw

    init(type: UInt8) {
        switch type {
        case 0: self = .none
        case 1...5: self = .armor
        case 6: self = .charm
        case 7...11, 13...19: self = .weapon
        default: self = .raw
        }
    }
}

struct EquipmentSlot: Equatable {
    var bytes: [UInt8]

    init() {
        bytes = Array(repeating: 0, count: 16)
    }

    init(bytes: [UInt8]) {
        var value = bytes
        if value.count < 16 {
            value.append(contentsOf: Array(repeating: 0, count: 16 - value.count))
        }
        self.bytes = Array(value.prefix(16))
    }

    var equipmentType: UInt8 { bytes[0] }
    var identifier: UInt16 { UInt16(bytes[2]) | (UInt16(bytes[3]) << 8) }
    var kind: EquipmentKind { EquipmentKind(type: bytes[0]) }
}

// MARK: - Armor / weapon / charm views over the 16 raw bytes

struct ArmorData: Equatable {
    var equipmentType: UInt8 = 0
    var upgradeLevel: UInt8 = 0
    var identifier: UInt16 = 0
    var foo31: UInt8 = 0
    var blueComponent: UInt8 = 0
    var greenComponent: UInt8 = 0
    var redComponent: UInt8 = 0
    var firstJewelIdentifier: UInt16 = 0
    var secondJewelIdentifier: UInt16 = 0
    var thirdJewelIdentifier: UInt16 = 0
    var foo81: UInt8 = 0
    var foo82: UInt8 = 0

    init() {}

    init(bytes: [UInt8]) {
        let b = EquipmentSlot(bytes: bytes).bytes
        equipmentType = b[0]
        upgradeLevel = b[1]
        identifier = UInt16(b[2]) | (UInt16(b[3]) << 8)
        foo31 = b[4]
        blueComponent = b[5]
        greenComponent = b[6]
        redComponent = b[7]
        firstJewelIdentifier = UInt16(b[8]) | (UInt16(b[9]) << 8)
        secondJewelIdentifier = UInt16(b[10]) | (UInt16(b[11]) << 8)
        thirdJewelIdentifier = UInt16(b[12]) | (UInt16(b[13]) << 8)
        foo81 = b[14]
        foo82 = b[15]
    }

    func encoded() -> [UInt8] {
        [
            equipmentType,
            upgradeLevel,
            UInt8(identifier % 0x100),
            UInt8(identifier / 0x100),
            foo31,
            blueComponent,
            greenComponent,
            redComponent,
            UInt8(firstJewelIdentifier % 0x100),
            UInt8(firstJewelIdentifier / 0x100),
            UInt8(secondJewelIdentifier % 0x100),
            UInt8(secondJewelIdentifier / 0x100),
            UInt8(thirdJewelIdentifier % 0x100),
            UInt8(thirdJewelIdentifier / 0x100),
            foo81,
            foo82,
        ]
    }
}

struct CharmData: Equatable {
    var equipmentType: UInt8 = 6
    var slotsCount: UInt8 = 0
    var identifier: UInt16 = 0
    var firstSkillIdentifier: UInt8 = 0
    var firstSkillValue: UInt8 = 0
    var secondSkillIdentifier: UInt8 = 0
    var secondSkillValue: UInt8 = 0
    var firstJewelIdentifier: UInt16 = 0
    var secondJewelIdentifier: UInt16 = 0
    var thirdJewelIdentifier: UInt16 = 0
    var foo81: UInt8 = 0
    var foo82: UInt8 = 0

    init() {}

    init(bytes: [UInt8]) {
        let b = EquipmentSlot(bytes: bytes).bytes
        equipmentType = b[0]
        slotsCount = b[1]
        identifier = UInt16(b[2]) | (UInt16(b[3]) << 8)
        firstSkillIdentifier = b[4]
        firstSkillValue = b[5]
        secondSkillIdentifier = b[6]
        secondSkillValue = b[7]
        firstJewelIdentifier = UInt16(b[8]) | (UInt16(b[9]) << 8)
        secondJewelIdentifier = UInt16(b[10]) | (UInt16(b[11]) << 8)
        thirdJewelIdentifier = UInt16(b[12]) | (UInt16(b[13]) << 8)
        foo81 = b[14]
        foo82 = b[15]
    }

    func encoded() -> [UInt8] {
        [
            equipmentType,
            slotsCount,
            UInt8(identifier % 0x100),
            UInt8(identifier / 0x100),
            firstSkillIdentifier,
            firstSkillValue,
            secondSkillIdentifier,
            secondSkillValue,
            UInt8(firstJewelIdentifier % 0x100),
            UInt8(firstJewelIdentifier / 0x100),
            UInt8(secondJewelIdentifier % 0x100),
            UInt8(secondJewelIdentifier / 0x100),
            UInt8(thirdJewelIdentifier % 0x100),
            UInt8(thirdJewelIdentifier / 0x100),
            foo81,
            foo82,
        ]
    }
}

struct WeaponData: Equatable {
    var equipmentType: UInt8 = 0
    var foo12: UInt8 = 0
    var identifier: UInt16 = 0
    var foo31: UInt8 = 0
    var foo32: UInt8 = 0
    var foo41: UInt8 = 0
    var foo42: UInt8 = 0
    var firstJewelIdentifier: UInt16 = 0
    var secondJewelIdentifier: UInt16 = 0
    var thirdJewelIdentifier: UInt16 = 0
    var foo81: UInt8 = 0
    var foo82: UInt8 = 0

    init() {}

    init(bytes: [UInt8]) {
        let b = EquipmentSlot(bytes: bytes).bytes
        equipmentType = b[0]
        foo12 = b[1]
        identifier = UInt16(b[2]) | (UInt16(b[3]) << 8)
        foo31 = b[4]
        foo32 = b[5]
        foo41 = b[6]
        foo42 = b[7]
        firstJewelIdentifier = UInt16(b[8]) | (UInt16(b[9]) << 8)
        secondJewelIdentifier = UInt16(b[10]) | (UInt16(b[11]) << 8)
        thirdJewelIdentifier = UInt16(b[12]) | (UInt16(b[13]) << 8)
        foo81 = b[14]
        foo82 = b[15]
    }

    func encoded() -> [UInt8] {
        [
            equipmentType,
            foo12,
            UInt8(identifier % 0x100),
            UInt8(identifier / 0x100),
            foo31,
            foo32,
            foo41,
            foo42,
            UInt8(firstJewelIdentifier % 0x100),
            UInt8(firstJewelIdentifier / 0x100),
            UInt8(secondJewelIdentifier % 0x100),
            UInt8(secondJewelIdentifier / 0x100),
            UInt8(thirdJewelIdentifier % 0x100),
            UInt8(thirdJewelIdentifier / 0x100),
            foo81,
            foo82,
        ]
    }
}

// MARK: - String helpers

extension Collection {
    subscript(safe index: Index) -> Element? {
        indices.contains(index) ? self[index] : nil
    }
}

extension String {
    init(utf8Truncated text: String, maxBytes: Int) {
        var result = ""
        var count = 0
        for scalar in text.unicodeScalars {
            let piece = String(scalar)
            let size = piece.utf8.count
            if count + size > maxBytes { break }
            result.append(piece)
            count += size
        }
        self = result
    }

    var utf8ByteCount: Int { utf8.count }
}

// MARK: - Save data model

struct SaveData: Equatable {
    static let nameByteLimit = 10

    var sex: UInt8 = 0
    var face: UInt8 = 0
    var hair: UInt8 = 0
    var voice: UInt8 = 0
    var name: String = ""
    var money: UInt32 = 0
    var mogapoint: UInt32 = 0
    var inventory: [[ItemSlot]] = []
    var pouch: [[ItemSlot]] = []
    var chest: [[ItemSlot]] = []
    var box: [[EquipmentSlot]] = []

    init() {
        inventory = Array(repeating: Array(repeating: ItemSlot(), count: 8), count: 3)
        pouch = Array(repeating: Array(repeating: ItemSlot(), count: 8), count: 4)
        chest = Array(repeating: Array(repeating: ItemSlot(), count: 100), count: 10)
        box = Array(repeating: Array(repeating: EquipmentSlot(), count: 100), count: 10)
    }

    init(snapshot: MH3USaveSnapshot) {
        sex = snapshot.sex
        face = snapshot.face
        hair = snapshot.hair
        voice = snapshot.voice
        name = Self.decodeName(snapshot.nameData)
        money = snapshot.money
        mogapoint = snapshot.mogapoint

        func padded<T>(_ array: [[T]], pages: Int, rows: Int, make: () -> T) -> [[T]] {
            var result: [[T]] = []
            for pageIndex in 0..<pages {
                var row: [T] = []
                let source = pageIndex < array.count ? array[pageIndex] : []
                for rowIndex in 0..<rows {
                    row.append(rowIndex < source.count ? source[rowIndex] : make())
                }
                result.append(row)
            }
            return result
        }

        inventory = padded(snapshot.inventory.map { $0.map { ItemSlot(id: $0.itemID, count: $0.count) } },
                           pages: 3, rows: 8, make: { ItemSlot() })
        pouch = padded(snapshot.pouch.map { $0.map { ItemSlot(id: $0.itemID, count: $0.count) } },
                       pages: 4, rows: 8, make: { ItemSlot() })
        chest = padded(snapshot.chest.map { $0.map { ItemSlot(id: $0.itemID, count: $0.count) } },
                       pages: 10, rows: 100, make: { ItemSlot() })
        box = padded(snapshot.box.map { $0.map { EquipmentSlot(bytes: [UInt8]($0.bytes)) } },
                     pages: 10, rows: 100, make: { EquipmentSlot() })
    }

    var characterName: String {
        name
    }

    static func decodeName(_ data: Data) -> String {
        let bytes = [UInt8](data.prefix(nameByteLimit))
        let prefix = bytes.prefix { $0 != 0 }
        if let decoded = String(bytes: prefix, encoding: .utf8) {
            return decoded
        }
        return String(bytes: prefix, encoding: .isoLatin1) ?? ""
    }

    static func encodeName(_ name: String) -> Data {
        var bytes = Array(String(utf8Truncated: name, maxBytes: nameByteLimit).utf8)
        if bytes.count < nameByteLimit {
            bytes.append(contentsOf: Array(repeating: 0, count: nameByteLimit - bytes.count))
        }
        return Data(bytes.prefix(nameByteLimit))
    }

    func makeSnapshot() -> MH3USaveSnapshot {
        let snapshot = MH3USaveSnapshot()
        snapshot.sex = sex
        snapshot.face = face
        snapshot.hair = hair
        snapshot.voice = voice
        snapshot.nameData = Self.encodeName(name)
        snapshot.money = money
        snapshot.mogapoint = mogapoint
        snapshot.inventory = inventory.map { page in
            page.map { slot in
                let object = MH3UItemSlot()
                object.itemID = slot.id
                object.count = slot.count
                return object
            }
        }
        snapshot.pouch = pouch.map { page in
            page.map { slot in
                let object = MH3UItemSlot()
                object.itemID = slot.id
                object.count = slot.count
                return object
            }
        }
        snapshot.chest = chest.map { page in
            page.map { slot in
                let object = MH3UItemSlot()
                object.itemID = slot.id
                object.count = slot.count
                return object
            }
        }
        snapshot.box = box.map { page in
            page.map { slot in
                let object = MH3UEquipmentSlot()
                object.bytes = Data(slot.bytes)
                return object
            }
        }
        return snapshot
    }
}

// MARK: - Character editing draft

struct CharacterDraft: Equatable {
    var name: String = ""
    var sex: UInt32 = 1
    var face: UInt32 = 1
    var hair: UInt32 = 1
    var voice: UInt32 = 1
    var money: Int = 0
    var mogapoint: Int = 0

    init() {}

    init(save: SaveData) {
        name = save.name
        sex = UInt32(save.sex) + 1
        face = UInt32(save.face) + 1
        hair = UInt32(save.hair) + 1
        voice = UInt32(save.voice) + 1
        money = Int(save.money)
        mogapoint = Int(save.mogapoint)
    }

    func apply(to save: inout SaveData) {
        save.name = String(utf8Truncated: name, maxBytes: SaveData.nameByteLimit)
        save.sex = UInt8(clamping: max(0, Int(sex) - 1))
        save.face = UInt8(clamping: max(0, Int(face) - 1))
        save.hair = UInt8(clamping: max(0, Int(hair) - 1))
        save.voice = UInt8(clamping: max(0, Int(voice) - 1))
        save.money = UInt32(clamping: money)
        save.mogapoint = UInt32(clamping: mogapoint)
    }
}

// MARK: - Sidebar & editing targets

enum SidebarItem: String, CaseIterable, Identifiable, Hashable {
    case dashboard
    case character
    case inventory
    case pouch
    case chest
    case box
    case options
    case about

    var id: String { rawValue }

    var title: String {
        switch self {
        case .dashboard: return "概览"
        case .character: return "角色信息"
        case .inventory: return "剑士背包"
        case .pouch: return "枪手背包"
        case .chest: return "物品箱"
        case .box: return "装备箱"
        case .options: return "选项"
        case .about: return "关于"
        }
    }

    var symbol: String {
        switch self {
        case .dashboard: return "rectangle.3.group"
        case .character: return "person.crop.circle"
        case .inventory: return "backpack"
        case .pouch: return "bag"
        case .chest: return "shippingbox"
        case .box: return "tshirt"
        case .options: return "gearshape"
        case .about: return "info.circle"
        }
    }

    var requiresSave: Bool {
        switch self {
        case .character, .inventory, .pouch, .chest, .box: return true
        default: return false
        }
    }

    static let editingItems: [SidebarItem] = [.character, .inventory, .pouch, .chest, .box]
    static let systemItems: [SidebarItem] = [.options, .about]
}

enum ItemContainer: String {
    case inventory
    case pouch
    case chest

    var title: String {
        switch self {
        case .inventory: return "剑士背包编辑"
        case .pouch: return "枪手背包编辑"
        case .chest: return "物品箱编辑"
        }
    }

    var subtitle: String {
        switch self {
        case .inventory: return "点击格子可编辑对应道具；剑士背包共 3 页，每页 8 格。"
        case .pouch: return "点击格子可编辑对应道具；枪手背包共 4 页，每页 8 格。"
        case .chest: return "点击格子可编辑对应道具；物品箱共 10 页 × 100 格。"
        }
    }

    var pageCount: Int {
        switch self {
        case .inventory: return 3
        case .pouch: return 4
        case .chest: return 10
        }
    }

    var slotsPerPage: Int {
        switch self {
        case .inventory, .pouch: return 8
        case .chest: return 100
        }
    }

    var columns: Int {
        switch self {
        case .inventory, .pouch: return 4
        case .chest: return 10
        }
    }
}

struct ItemEditTarget: Identifiable {
    let id = UUID()
    let container: ItemContainer
    let page: Int
    let index: Int

    var contextDescription: String {
        "\(container.title.replacingOccurrences(of: "编辑", with: "")) · 第 \(page + 1) 页 / 第 \(index + 1) 格"
    }
}

struct EquipmentEditTarget: Identifiable {
    let id = UUID()
    let page: Int
    let index: Int

    var contextDescription: String {
        "装备箱 · 第 \(page + 1) 页 / 第 \(index + 1) 格"
    }
}
