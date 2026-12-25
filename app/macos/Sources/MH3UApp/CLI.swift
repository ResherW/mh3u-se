import AppKit
import Foundation
import MH3UCoreBridge

enum CLI {
    static func handleIfNeeded() {
        let arguments = CommandLine.arguments
        if arguments.contains("--version") || arguments.contains("-v") {
            print(versionText)
            exit(0)
        }
        if arguments.contains("--help") || arguments.contains("-h") {
            print(helpText)
            exit(0)
        }
        if let index = arguments.firstIndex(of: "--selftest") {
            guard index + 1 < arguments.count else {
                fputs("usage: MH3USaveEditor --selftest <savefile>\n", stderr)
                exit(2)
            }
            exit(runSelfTest(savePath: arguments[index + 1]))
        }
    }

    static var versionText: String {
        """
        \(AppInfo.name) (\(AppInfo.nameEn)) v\(AppInfo.version) (\(AppInfo.versionFull))
        Architecture: \(AppInfo.universalArch) — running \(AppInfo.runningArch)
        UI: SwiftUI · macOS 27 native (Liquid Glass), fallback material on older macOS
        Distribution channel: \(AppInfo.distribution.editionTitle)
        Repository: \(AppInfo.distribution.repoURL.absoluteString)
        Original author: \(AppInfo.originalAuthor) <\(AppInfo.upstreamURL.absoluteString)>
        Localization & maintenance: \(AppInfo.maintainer) <\(AppInfo.giteaRepoURL.absoluteString)>
        Mirror: \(AppInfo.githubRepoURL.absoluteString)
        License: \(AppInfo.license)
        Copyright (C) gocario; modified work Copyright (C) 2026 Resher
        """
    }

    static var helpText: String {
        """
        \(AppInfo.name) v\(AppInfo.version) — macOS

        Usage:
          MH3USaveEditor [--version] [--help]
          MH3USaveEditor --selftest <savefile>

        Options:
          --version       Print version, architecture, credits and license information
          --help          Show this help
          --selftest FILE Run a non-GUI round-trip self test against an MH3U save file
        """
    }

    static func runSelfTest(savePath: String) -> Int32 {
        var failures: [String] = []
        func check(_ condition: Bool, _ message: String) {
            if condition {
                print("  ok: \(message)")
            } else {
                failures.append(message)
                print("  FAIL: \(message)")
            }
        }

        print("== MH3U Save Editor macOS self test ==")
        print("version: \(AppInfo.version) channel=\(AppInfo.distribution.channel) running=\(AppInfo.runningArch)")

        // 1. Datasets
        do {
            let bridge = try MH3UDatasets.load(language: .chinese)
            let datasets = Datasets(bridge: bridge)
            print("datasets: items=\(datasets.items.count) equipmentTypes=\(datasets.equipmentTypes.count) skills=\(datasets.skills.count) jewels=\(datasets.jewels.count) headArmors=\(datasets.headArmors.count) weapons=\(datasets.gsWeapons.count)")
            check(datasets.items.count > 0, "items dataset loaded")
            check(datasets.equipmentTypes.count >= 19, "equipment types dataset loaded")
            check(datasets.skills.count > 0, "skills dataset loaded")
            check(datasets.jewels.count > 0, "jewels dataset loaded")
            check(datasets.charms.count > 0, "charms dataset loaded")
        } catch {
            print("  FAIL: dataset load error: \(error)")
            failures.append("dataset load")
        }

        // 2. SF Symbols used by the UI
        let symbols = SidebarItem.allCases.map(\.symbol) + [
            "folder", "square.and.arrow.down", "square.and.arrow.down.on.square",
            "ellipsis.circle", "doc.badge.plus", "doc.text", "bolt", "person.2",
            "lightbulb", "shield.lefthalf.filled", "sparkles", "square.grid.3x3",
            "arrow.up.right.square", "c.circle", "checkmark.circle.fill",
            "pencil.circle.fill",
        ]
        let missingSymbols = symbols.filter { NSImage(systemSymbolName: $0, accessibilityDescription: nil) == nil }
        check(missingSymbols.isEmpty, "SF Symbols available\(missingSymbols.isEmpty ? "" : " (missing: \(missingSymbols))")")

        // 3. Pure model round trips
        check(String(utf8Truncated: "猎人测试", maxBytes: 10) == "猎人测", "UTF-8 name truncation to 10 bytes")
        let armorRaw: [UInt8] = [5, 3, 0x34, 0x12, 9, 10, 20, 30, 0x01, 0x00, 0x02, 0x00, 0x03, 0x00, 7, 8]
        check(ArmorData(bytes: armorRaw).encoded() == armorRaw, "ArmorData byte roundtrip")
        var charmRaw = armorRaw
        charmRaw[0] = 6
        check(CharmData(bytes: charmRaw).encoded() == charmRaw, "CharmData byte roundtrip")
        var weaponRaw = armorRaw
        weaponRaw[0] = 7
        check(WeaponData(bytes: weaponRaw).encoded() == weaponRaw, "WeaponData byte roundtrip")
        check(EquipmentSlot(bytes: armorRaw).kind == .armor, "equipment subtype mapping (armor)")
        check(EquipmentSlot(bytes: charmRaw).kind == .charm, "equipment subtype mapping (charm)")
        check(EquipmentSlot(bytes: weaponRaw).kind == .weapon, "equipment subtype mapping (weapon)")

        // 4. Save load / mutate / write / reload
        do {
            let document = try MH3USaveDocument.load(fromFile: savePath)
            let original = SaveData(snapshot: document.snapshot())
            print("loaded save: name=\"\(original.characterName)\" money=\(original.money) moga=\(original.mogapoint)")

            var modified = original
            modified.name = String(utf8Truncated: "猎人测试", maxBytes: 10)
            modified.sex = (original.sex + 1) & 1
            modified.face = (original.face + 1) & 0xFF
            modified.hair = (original.hair + 1) & 0xFF
            modified.voice = (original.voice + 1) & 0xFF
            modified.money = 123456789
            modified.mogapoint = 987654
            modified.inventory[0][0] = ItemSlot(id: 1, count: 99)
            modified.pouch[3][7] = ItemSlot(id: 2, count: 7)
            modified.chest[9][99] = ItemSlot(id: 3, count: 42)
            modified.box[0][0] = EquipmentSlot(bytes: armorRaw)
            modified.box[9][99] = EquipmentSlot(bytes: weaponRaw)

            let tmpPath = "/tmp/mh3u_macos_selftest_\(getpid())"
            defer { try? FileManager.default.removeItem(atPath: tmpPath) }
            try document.write(modified.makeSnapshot(), toFile: tmpPath)

            check(FileManager.default.fileExists(atPath: tmpPath), "temp save written")
            let attributes = try FileManager.default.attributesOfItem(atPath: tmpPath)
            let fileSize = (attributes[.size] as? NSNumber)?.intValue ?? -1
            check(fileSize == 35328, "written save size is 35328 bytes (got \(fileSize))")
            check(document.path == tmpPath, "document path updated after save-as")

            let reloadedDocument = try MH3USaveDocument.load(fromFile: tmpPath)
            let reloaded = SaveData(snapshot: reloadedDocument.snapshot())
            check(reloaded == modified, "save snapshot roundtrip equals modified data")

            let originalAgain = try MH3USaveDocument.load(fromFile: savePath)
            check(SaveData(snapshot: originalAgain.snapshot()) == original, "original save file untouched")

            if let originalData = try? Data(contentsOf: URL(fileURLWithPath: savePath)),
               let newData = try? Data(contentsOf: URL(fileURLWithPath: tmpPath)) {
                check(originalData.prefix(4) == newData.prefix(4), "header bytes (0x0000...0x0003) preserved")
                check(originalData.suffix(35328 - 0x5B30) == newData.suffix(35328 - 0x5B30),
                      "trailing bytes after 0x5b30 preserved")
                let nameSlice = newData.subdata(in: 0x0007..<0x0011)
                let decodedName = SaveData.decodeName(nameSlice)
                check(decodedName == "猎人测", "character name written at 0x0007 (got \"\(decodedName)\")")
            }
        } catch {
            print("  FAIL: save roundtrip error: \(error)")
            failures.append("save roundtrip")
        }

        // 5. Language switching round trip
        do {
            let english = try MH3UDatasets.load(language: .english)
            check(english.items.count > 0 && english.language.rawValue == MH3UDataLanguage.english.rawValue, "English dataset loads")
            let chinese = try MH3UDatasets.load(language: .chinese)
            check(chinese.items.count > 0 && chinese.language.rawValue == MH3UDataLanguage.chinese.rawValue, "Chinese dataset reloads")
        } catch {
            print("  FAIL: language switch error: \(error)")
            failures.append("language switch")
        }

        if failures.isEmpty {
            print("SELFTEST PASSED")
            return 0
        }
        print("SELFTEST FAILED: \(failures.count) failure(s)")
        return 1
    }
}
