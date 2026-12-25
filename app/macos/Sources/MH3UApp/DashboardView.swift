import SwiftUI

struct DashboardView: View {
    @EnvironmentObject private var model: AppModel

    private let twoColumns = [
        GridItem(.flexible(minimum: 300), spacing: 16, alignment: .top),
        GridItem(.flexible(minimum: 300), spacing: 16, alignment: .top),
    ]

    var body: some View {
        ScrollView {
            VStack(alignment: .leading, spacing: 16) {
                SubtitleBar("管理《怪物猎人3G HD》存档的角色信息、背包、物品箱与装备") {
                    StatusBadge(loaded: model.hasSave)
                }

                LazyVGrid(columns: twoColumns, alignment: .leading, spacing: 16) {
                    SaveSummaryCard()
                    QuickActionsCard()
                    DeveloperCard()
                    TipsCard()
                }
                .padding(.horizontal, AppTheme.pagePadding)
                .padding(.bottom, 22)
            }
            .padding(.top, 4)
        }
        .pageBackground()
    }
}

// MARK: - Current save card

private struct SaveSummaryCard: View {
    @EnvironmentObject private var model: AppModel

    var body: some View {
        GlassCard {
            CardHeader(title: "当前存档", systemImage: "doc.text")

            if let save = model.save {
                VStack(alignment: .leading, spacing: 9) {
                    InfoRow(label: "存档文件", value: model.filePath ?? "—")
                    InfoRow(label: "角色名称", value: save.characterName.isEmpty ? "（未命名）" : save.characterName)
                    InfoRow(label: "持有金钱", value: "\(formatNumber(save.money)) z")
                    InfoRow(label: "莫加点数", value: "\(formatNumber(save.mogapoint)) pt")
                    InfoRow(label: "角色外观", value: appearanceSummary(save))
                }
                Text("已读取存档，可开始编辑。修改完成后点击「保存存档」，并建议保留原始存档备份。")
                    .font(.caption)
                    .foregroundStyle(.secondary)
                    .fixedSize(horizontal: false, vertical: true)
            } else {
                VStack(spacing: 10) {
                    Image(systemName: "doc.badge.plus")
                        .font(.system(size: 30, weight: .regular))
                        .foregroundStyle(.secondary)
                    Text("尚未读取存档")
                        .font(.headline)
                    Text("点击「读取存档」选择 3DS / Wii U 存档中的 user1、user2 或 user3 文件（35328 字节）。")
                        .font(.callout)
                        .foregroundStyle(.secondary)
                        .multilineTextAlignment(.center)
                        .fixedSize(horizontal: false, vertical: true)
                    Button {
                        model.presentOpenPanel()
                    } label: {
                        Label("读取存档…", systemImage: "folder")
                            .frame(minWidth: 120)
                    }
                    .prominentGlassButton()
                    .padding(.top, 2)
                }
                .frame(maxWidth: .infinity)
                .padding(.vertical, 18)
            }
        }
    }

    private func appearanceSummary(_ save: SaveData) -> String {
        let sex = model.datasets.datasetName(model.datasets.sexs, UInt32(save.sex) + 1) ?? "未知"
        let face = model.datasets.datasetName(model.datasets.faces, UInt32(save.face) + 1) ?? "未知"
        let hair = model.datasets.datasetName(model.datasets.hairs, UInt32(save.hair) + 1) ?? "未知"
        let voice = model.datasets.datasetName(model.datasets.voices, UInt32(save.voice) + 1) ?? "未知"
        return "性别：\(sex) · 脸型：\(face) · 发型：\(hair) · 声线：\(voice)"
    }

    private func formatNumber(_ value: UInt32) -> String {
        let formatter = NumberFormatter()
        formatter.numberStyle = .decimal
        formatter.locale = Locale(identifier: "zh_CN")
        return formatter.string(from: NSNumber(value: value)) ?? "\(value)"
    }
}

// MARK: - Quick actions card

private struct QuickActionsCard: View {
    @EnvironmentObject private var model: AppModel

    private let columns = [
        GridItem(.flexible(), spacing: 8),
        GridItem(.flexible(), spacing: 8),
    ]

    var body: some View {
        GlassCard {
            CardHeader(title: "快捷操作", systemImage: "bolt")

            LazyVGrid(columns: columns, spacing: 8) {
                QuickActionButton(title: "读取存档", systemImage: "folder", prominent: true) {
                    model.presentOpenPanel()
                }
                QuickActionButton(title: "保存存档", systemImage: "square.and.arrow.down") {
                    model.saveToCurrentFile()
                }
                .disabled(!model.hasSave)
                QuickActionButton(title: "另存为…", systemImage: "square.and.arrow.down.on.square") {
                    model.presentSavePanel()
                }
                .disabled(!model.hasSave)
                QuickActionButton(title: "角色信息", systemImage: "person.crop.circle") {
                    model.selectedSidebar = .character
                }
                .disabled(!model.hasSave)
                QuickActionButton(title: "剑士背包", systemImage: "backpack") {
                    model.selectedSidebar = .inventory
                }
                .disabled(!model.hasSave)
                QuickActionButton(title: "枪手背包", systemImage: "bag") {
                    model.selectedSidebar = .pouch
                }
                .disabled(!model.hasSave)
                QuickActionButton(title: "物品箱", systemImage: "shippingbox") {
                    model.selectedSidebar = .chest
                }
                .disabled(!model.hasSave)
                QuickActionButton(title: "装备箱", systemImage: "tshirt") {
                    model.selectedSidebar = .box
                }
                .disabled(!model.hasSave)
            }

            Text("也可以使用左侧导航打开各个编辑页面。")
                .font(.caption)
                .foregroundStyle(.secondary)
        }
    }
}

private struct QuickActionButton: View {
    let title: String
    let systemImage: String
    var prominent: Bool = false
    let action: () -> Void

    var body: some View {
        if prominent {
            button.prominentGlassButton()
        } else {
            button.glassButton()
        }
    }

    private var button: some View {
        Button(action: action) {
            Label(title, systemImage: systemImage)
                .font(.callout.weight(.medium))
                .frame(maxWidth: .infinity)
                .padding(.vertical, 4)
        }
        .controlSize(.large)
        .frame(maxWidth: .infinity)
    }
}

// MARK: - Developer information card

private struct DeveloperCard: View {
    @EnvironmentObject private var model: AppModel

    var body: some View {
        GlassCard {
            CardHeader(title: "开发者信息", systemImage: "person.2")

            VStack(alignment: .leading, spacing: 10) {
                CreditLine(
                    role: "原始开发者",
                    name: AppInfo.originalAuthor,
                    links: [LinkItem(title: "github.com/gocario/mh3u-se", url: AppInfo.upstreamURL)]
                )
                CreditLine(
                    role: "汉化 / 跨平台维护",
                    name: AppInfo.maintainer,
                    links: [
                        LinkItem(title: "gitea.resher.top/Resher/mh3u-se", url: AppInfo.giteaRepoURL),
                        LinkItem(title: "github.com/ResherW/mh3u-se", url: AppInfo.githubRepoURL),
                    ]
                )
                Divider().opacity(0.5)
                InfoRow(label: "版本与许可", value: "v\(AppInfo.version) · \(AppInfo.license)")
                InfoRow(label: "界面规范", value: "macOS 27 原生 SwiftUI · Liquid Glass")
                InfoRow(label: "发行版本", value: "\(AppInfo.distribution.editionTitle) · \(AppInfo.universalArch)")
            }

            Button {
                model.selectedSidebar = .about
            } label: {
                Label("查看完整关于与致谢…", systemImage: "info.circle")
            }
            .glassButton()
        }
    }
}

struct LinkItem: Identifiable {
    let id = UUID()
    let title: String
    let url: URL
}

struct CreditLine: View {
    let role: String
    let name: String
    let links: [LinkItem]

    var body: some View {
        VStack(alignment: .leading, spacing: 3) {
            Text(role)
                .font(.caption)
                .foregroundStyle(.secondary)
            HStack(spacing: 8) {
                Text(name)
                    .font(.callout.weight(.semibold))
                ForEach(links) { item in
                    Link(destination: item.url) {
                        Text(item.title)
                            .font(.caption)
                            .lineLimit(1)
                    }
                    .help(item.title)
                }
            }
        }
    }
}

// MARK: - Tips card

private struct TipsCard: View {
    private let steps = [
        "读取存档：选择 3DS / Wii U 存档中的 user1 / user2 / user3 文件（35328 字节）。",
        "编辑内容：在左侧打开角色信息、背包、物品箱或装备箱，点击格子或表单进行修改。",
        "保存存档：修改完成后点击「保存存档」写回文件；也可使用「另存为…」保留副本。",
    ]

    var body: some View {
        GlassCard {
            CardHeader(title: "使用提示", systemImage: "lightbulb")

            VStack(alignment: .leading, spacing: 10) {
                ForEach(Array(steps.enumerated()), id: \.offset) { index, step in
                    HStack(alignment: .top, spacing: 10) {
                        Text("\(index + 1)")
                            .font(.caption.weight(.bold))
                            .foregroundStyle(Color.accentColor)
                            .frame(width: 20, height: 20)
                            .background(Color.accentColor.opacity(0.14), in: Circle())
                        Text(step)
                            .font(.callout)
                            .fixedSize(horizontal: false, vertical: true)
                    }
                }
            }

            Text("提示：建议在修改前备份原始存档文件，避免数据丢失。")
                .font(.caption)
                .foregroundStyle(.secondary)
        }
    }
}
