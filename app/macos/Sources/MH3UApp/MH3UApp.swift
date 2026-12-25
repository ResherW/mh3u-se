import SwiftUI

@main
struct MH3USaveEditorApp: App {
    @StateObject private var model = AppModel()

    init() {
        CLI.handleIfNeeded()
    }

    var body: some Scene {
        WindowGroup {
            ContentView()
                .environmentObject(model)
                .frame(minWidth: 980, minHeight: 640)
        }
        .windowStyle(.automatic)
        .windowResizability(.contentMinSize)
        .defaultSize(width: 1180, height: 780)
        .commands {
            AppCommands(model: model)
        }
    }
}

struct AppCommands: Commands {
    @ObservedObject var model: AppModel

    var body: some Commands {
        CommandGroup(replacing: .newItem) {
            Button("读取存档…") {
                model.presentOpenPanel()
            }
            .keyboardShortcut("o", modifiers: .command)

            Divider()

            Button("保存存档") {
                model.saveToCurrentFile()
            }
            .keyboardShortcut("s", modifiers: .command)
            .disabled(!model.hasSave)

            Button("另存为…") {
                model.presentSavePanel()
            }
            .keyboardShortcut("s", modifiers: [.command, .shift])
            .disabled(!model.hasSave)
        }

        CommandGroup(replacing: .appSettings) {
            Button("选项…") {
                model.selectedSidebar = .options
            }
            .keyboardShortcut(",", modifiers: .command)
        }

        CommandGroup(replacing: .appInfo) {
            Button("关于 \(AppInfo.name)") {
                model.selectedSidebar = .about
            }
        }
    }
}
