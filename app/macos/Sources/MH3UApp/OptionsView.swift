import SwiftUI

struct OptionsView: View {
    @EnvironmentObject private var model: AppModel

    var body: some View {
        Form {
            Section {
                Picker("数据语言", selection: Binding(
                    get: { model.language },
                    set: { model.setLanguage($0) }
                )) {
                    ForEach(DataLanguage.allCases) { language in
                        Text(language.title).tag(language)
                    }
                }
                Text("切换语言后立即重新加载道具、装备、技能等 26 张游戏数据表；程序界面保持简体中文。")
                    .font(.caption)
                    .foregroundStyle(.secondary)
            } header: {
                Text("游戏数据语言")
            }

            Section {
                LabeledContent("界面规范") {
                    Text("macOS 27 原生 SwiftUI · Liquid Glass")
                        .foregroundStyle(.secondary)
                }
                LabeledContent("颜色模式") {
                    Text("跟随系统（浅色 / 深色自动切换）")
                        .foregroundStyle(.secondary)
                }
                LabeledContent("字体") {
                    Text("系统字体（SF Pro / 苹方）")
                        .foregroundStyle(.secondary)
                }
                LabeledContent("运行架构") {
                    Text("\(AppInfo.universalArch) · 当前 \(AppInfo.runningArch)")
                        .foregroundStyle(.secondary)
                }
                LabeledContent("发行版本") {
                    Text("\(AppInfo.distribution.editionTitle) · \(AppInfo.distribution.repoLabel)")
                        .foregroundStyle(.secondary)
                }
            } header: {
                Text("界面与外观")
            }

            Section {
                LabeledContent("存档大小") {
                    Text("35328 字节（user1 / user2 / user3）")
                        .foregroundStyle(.secondary)
                }
                LabeledContent("Windows 版") {
                    Text("Windows 11 Fluent Design（WinUI 3）· x64 / ARM64")
                        .foregroundStyle(.secondary)
                }
                LabeledContent("macOS 版") {
                    Text("SwiftUI · macOS 27 原生样式 · Intel + Apple Silicon")
                        .foregroundStyle(.secondary)
                }
            } header: {
                Text("关于数据")
            }
        }
        .formStyle(.grouped)
        .pageBackground()
    }
}
