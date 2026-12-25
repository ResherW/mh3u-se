import AppKit
import SwiftUI

struct AboutView: View {
    var body: some View {
        ScrollView {
            VStack(spacing: 18) {
                VStack(spacing: 10) {
                    Image(nsImage: NSApp.applicationIconImage)
                        .resizable()
                        .interpolation(.high)
                        .frame(width: 96, height: 96)
                    Text(AppInfo.name)
                        .font(.largeTitle.weight(.bold))
                    Text("v\(AppInfo.version) · 简体中文版 · macOS \(AppInfo.universalArch)")
                        .font(.callout)
                        .foregroundStyle(.secondary)
                    Text(AppInfo.description)
                        .font(.callout)
                        .foregroundStyle(.secondary)
                }
                .padding(.top, 26)

                GlassCard {
                    CardHeader(title: "开发者信息", systemImage: "person.2")

                    CreditLine(
                        role: "原始开发者 / Original Author",
                        name: AppInfo.originalAuthor,
                        links: [LinkItem(title: "github.com/gocario/mh3u-se", url: AppInfo.upstreamURL)]
                    )

                    CreditLine(
                        role: "简体中文汉化 / macOS 与 Windows 维护",
                        name: AppInfo.maintainer,
                        links: [
                            LinkItem(title: "gitea.resher.top/Resher/mh3u-se", url: AppInfo.giteaRepoURL),
                            LinkItem(title: "github.com/ResherW/mh3u-se", url: AppInfo.githubRepoURL),
                        ]
                    )

                    Divider().opacity(0.5)

                    InfoRow(label: "开源许可证", value: "GNU General Public License v3.0 or later (GPL-3.0-or-later)")
                    InfoRow(label: "界面设计", value: "macOS 27 原生 SwiftUI · Liquid Glass · \(AppInfo.universalArch)")
                    InfoRow(label: "发行版本", value: "\(AppInfo.distribution.editionTitle) · \(AppInfo.distribution.repoLabel)")
                    InfoRow(label: "Windows 版本", value: "Windows 11 Fluent Design（WinUI 3）· x64 / ARM64")
                }

                GlassCard {
                    CardHeader(title: "版权与致谢", systemImage: "c.circle")

                    Text("MH3U Save Editor 原版由 gocario 开发并以 GPL-3.0 许可发布；本简体中文版由 Resher 在相同许可下完成全量汉化、Qt6 兼容性修复、Windows 11 Fluent 界面重构、macOS 27 原生 SwiftUI 界面开发，以及 Windows x64 / ARM64 与 macOS Universal（Intel + Apple Silicon）版本打包。")
                        .font(.callout)
                        .foregroundStyle(.secondary)
                        .fixedSize(horizontal: false, vertical: true)

                    Text("本软件是第三方存档编辑工具，与 CAPCOM / Nintendo 无任何关联；《怪物猎人》相关商标与版权归其各自权利人所有。")
                        .font(.caption)
                        .foregroundStyle(.tertiary)
                        .fixedSize(horizontal: false, vertical: true)
                }

                HStack(spacing: 10) {
                    AboutLinkButton(title: "上游 GitHub 仓库", url: AppInfo.upstreamURL)
                    AboutLinkButton(title: "本地化 Gitea 仓库", url: AppInfo.giteaRepoURL)
                    AboutLinkButton(title: "GitHub 仓库", url: AppInfo.githubRepoURL)
                }

                Text("Copyright © gocario · Modified work © 2026 Resher · GPL-3.0-or-later")
                    .font(.caption2)
                    .foregroundStyle(.tertiary)
                    .padding(.bottom, 26)
            }
            .frame(maxWidth: 760)
            .frame(maxWidth: .infinity)
            .padding(.horizontal, 24)
        }
        .pageBackground()
    }
}

private struct AboutLinkButton: View {
    let title: String
    let url: URL

    var body: some View {
        Button {
            NSWorkspace.shared.open(url)
        } label: {
            Label(title, systemImage: "arrow.up.right.square")
        }
        .glassButton()
    }
}
