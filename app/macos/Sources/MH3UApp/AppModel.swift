import AppKit
import Foundation
import SwiftUI
import MH3UCoreBridge

struct AlertInfo: Identifiable {
    let id = UUID()
    let title: String
    let message: String
}

@MainActor
final class AppModel: ObservableObject {
    @Published var language: DataLanguage = .chinese
    @Published var datasets: Datasets = Datasets()
    @Published var dataLoaded = false

    @Published var save: SaveData?
    @Published var filePath: String?
    @Published var selectedSidebar: SidebarItem? = .dashboard
    @Published var characterDraft: CharacterDraft = CharacterDraft()

    @Published var alertInfo: AlertInfo?
    @Published var toastMessage: String?

    private var document: MH3USaveDocument?
    private var toastTask: Task<Void, Never>?

    var hasSave: Bool { save != nil }

    var hasCharacterChanges: Bool {
        guard let save else { return false }
        return characterDraft != CharacterDraft(save: save)
    }

    init() {
        let stored = UserDefaults.standard.integer(forKey: "MH3UDataLanguage")
        let preferred = DataLanguage(rawValue: stored) ?? .chinese
        if !loadDatasets(preferred) {
            _ = loadDatasets(.chinese)
        }
    }

    // MARK: - Data tables

    @discardableResult
    private func loadDatasets(_ target: DataLanguage) -> Bool {
        do {
            let bridge = try MH3UDatasets.load(language: target.bridgeValue)
            datasets = Datasets(bridge: bridge)
            language = target
            dataLoaded = true
            return true
        } catch {
            dataLoaded = false
            alertInfo = AlertInfo(
                title: "数据加载失败",
                message: "无法加载游戏数据文件：\(error.localizedDescription)\n请确认 data/zh、data/en、data/fr 目录与应用程序资源完整。"
            )
            return false
        }
    }

    func setLanguage(_ target: DataLanguage) {
        guard target != language else { return }
        do {
            let bridge = try MH3UDatasets.load(language: target.bridgeValue)
            datasets = Datasets(bridge: bridge)
            language = target
            dataLoaded = true
            UserDefaults.standard.set(target.rawValue, forKey: "MH3UDataLanguage")
            showToast("数据语言已切换为 \(target.title)")
        } catch {
            alertInfo = AlertInfo(
                title: "切换语言失败",
                message: "无法加载 \(target.title) 数据文件：\(error.localizedDescription)"
            )
        }
    }

    // MARK: - Save file I/O

    func presentOpenPanel() {
        let panel = NSOpenPanel()
        panel.title = "打开存档文件"
        panel.message = "选择 3DS / Wii U 存档中的 user1、user2 或 user3 文件（35328 字节）"
        panel.prompt = "读取"
        panel.canChooseDirectories = false
        panel.canChooseFiles = true
        panel.allowsMultipleSelection = false
        if let filePath {
            panel.directoryURL = URL(fileURLWithPath: filePath).deletingLastPathComponent()
        } else {
            panel.directoryURL = FileManager.default.homeDirectoryForCurrentUser
        }
        if panel.runModal() == .OK, let url = panel.url {
            loadSave(from: url)
        }
    }

    func loadSave(from url: URL) {
        do {
            let loaded = try MH3USaveDocument.load(fromFile: url.path)
            let snapshot = loaded.snapshot()
            let data = SaveData(snapshot: snapshot)
            document = loaded
            save = data
            filePath = url.path
            characterDraft = CharacterDraft(save: data)
            if selectedSidebar == nil {
                selectedSidebar = .dashboard
            }
            showToast("已读取存档：\(url.lastPathComponent)")
        } catch {
            alertInfo = AlertInfo(
                title: "读取失败",
                message: "无法读取存档文件，请确认文件为有效的 MH3U 存档（大小至少 35328 字节）。\n\n\(error.localizedDescription)"
            )
        }
    }

    func presentSavePanel() {
        guard hasSave else { return }
        let panel = NSSavePanel()
        panel.title = "另存为存档文件"
        panel.prompt = "保存"
        panel.canCreateDirectories = true
        if let filePath {
            let current = URL(fileURLWithPath: filePath)
            panel.directoryURL = current.deletingLastPathComponent()
            panel.nameFieldStringValue = current.lastPathComponent
        } else {
            panel.nameFieldStringValue = "user1"
        }
        if panel.runModal() == .OK, let url = panel.url {
            _ = saveAs(to: url)
        }
    }

    @discardableResult
    func saveToCurrentFile() -> Bool {
        guard hasSave else { return false }
        guard let filePath else {
            presentSavePanel()
            return false
        }
        return writeCurrentSave(to: filePath)
    }

    @discardableResult
    func saveAs(to url: URL) -> Bool {
        guard hasSave else { return false }
        return writeCurrentSave(to: url.path)
    }

    private func commitPendingCharacterDraftIfNeeded() {
        guard var current = save, characterDraft != CharacterDraft(save: current) else { return }
        characterDraft.apply(to: &current)
        save = current
        characterDraft = CharacterDraft(save: current)
    }

    @discardableResult
    private func writeCurrentSave(to path: String) -> Bool {
        guard let document else {
            alertInfo = AlertInfo(title: "保存失败", message: "尚未读取存档文件。")
            return false
        }
        commitPendingCharacterDraftIfNeeded()
        guard let current = save else { return false }
        do {
            let snapshot = current.makeSnapshot()
            try document.write(snapshot, toFile: path)
            filePath = path
            showToast("存档已保存至：\(path)")
            return true
        } catch {
            alertInfo = AlertInfo(
                title: "保存失败",
                message: "无法写入存档文件，请检查目标路径是否可写。\n\n\(error.localizedDescription)"
            )
            return false
        }
    }

    // MARK: - Character editing

    func resetCharacterDraft() {
        guard let save else { return }
        characterDraft = CharacterDraft(save: save)
    }

    func commitCharacterDraft() {
        guard var current = save else { return }
        characterDraft.apply(to: &current)
        save = current
        characterDraft = CharacterDraft(save: current)
        showToast("角色信息已更新，点击「保存存档」写回文件")
    }

    // MARK: - Item & equipment slots

    func itemSlot(_ target: ItemEditTarget) -> ItemSlot? {
        guard let save else { return nil }
        switch target.container {
        case .inventory:
            guard target.page < save.inventory.count, target.index < save.inventory[target.page].count else { return nil }
            return save.inventory[target.page][target.index]
        case .pouch:
            guard target.page < save.pouch.count, target.index < save.pouch[target.page].count else { return nil }
            return save.pouch[target.page][target.index]
        case .chest:
            guard target.page < save.chest.count, target.index < save.chest[target.page].count else { return nil }
            return save.chest[target.page][target.index]
        }
    }

    func setItem(_ slot: ItemSlot, for target: ItemEditTarget) {
        guard var current = save else { return }
        switch target.container {
        case .inventory:
            guard target.page < current.inventory.count, target.index < current.inventory[target.page].count else { return }
            current.inventory[target.page][target.index] = slot
        case .pouch:
            guard target.page < current.pouch.count, target.index < current.pouch[target.page].count else { return }
            current.pouch[target.page][target.index] = slot
        case .chest:
            guard target.page < current.chest.count, target.index < current.chest[target.page].count else { return }
            current.chest[target.page][target.index] = slot
        }
        save = current
    }

    func equipmentSlot(_ target: EquipmentEditTarget) -> EquipmentSlot? {
        guard let save else { return nil }
        guard target.page < save.box.count, target.index < save.box[target.page].count else { return nil }
        return save.box[target.page][target.index]
    }

    func setEquipment(_ slot: EquipmentSlot, for target: EquipmentEditTarget) {
        guard var current = save else { return }
        guard target.page < current.box.count, target.index < current.box[target.page].count else { return }
        current.box[target.page][target.index] = slot
        save = current
    }

    // MARK: - Toast

    func showToast(_ message: String) {
        toastTask?.cancel()
        withAnimation(.snappy(duration: 0.25)) {
            toastMessage = message
        }
        toastTask = Task { [weak self] in
            try? await Task.sleep(nanoseconds: 2_800_000_000)
            guard !Task.isCancelled else { return }
            await MainActor.run {
                withAnimation(.easeInOut(duration: 0.2)) {
                    self?.toastMessage = nil
                }
            }
        }
    }
}
