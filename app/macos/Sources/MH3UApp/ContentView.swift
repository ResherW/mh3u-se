import SwiftUI

struct ContentView: View {
    @EnvironmentObject private var model: AppModel

    var body: some View {
        NavigationSplitView {
            SidebarView()
                .navigationSplitViewColumnWidth(min: 220, ideal: 240, max: 290)
        } detail: {
            DetailContainer(item: model.selectedSidebar ?? .dashboard)
                .frame(minWidth: 760, minHeight: 560)
        }
        .navigationSplitViewStyle(.balanced)
        .overlay(alignment: .bottom) {
            if let toast = model.toastMessage {
                ToastBanner(message: toast)
                    .padding(.bottom, 22)
                    .transition(.move(edge: .bottom).combined(with: .opacity))
                    .allowsHitTesting(false)
            }
        }
        .alert(item: $model.alertInfo) { info in
            Alert(
                title: Text(info.title),
                message: Text(info.message),
                dismissButton: .default(Text("好"))
            )
        }
    }
}

// MARK: - Sidebar

struct SidebarView: View {
    @EnvironmentObject private var model: AppModel

    var body: some View {
        List(selection: $model.selectedSidebar) {
            Section("工作区") {
                HStack(spacing: 8) {
                    Label(SidebarItem.dashboard.title, systemImage: SidebarItem.dashboard.symbol)
                    Spacer(minLength: 4)
                    if model.hasSave {
                        Circle()
                            .fill(Color.green)
                            .frame(width: 7, height: 7)
                    }
                }
                .tag(SidebarItem.dashboard)
            }

            Section("编辑内容") {
                ForEach(SidebarItem.editingItems) { item in
                    Label(item.title, systemImage: item.symbol)
                        .tag(item)
                        .disabled(item.requiresSave && !model.hasSave)
                }
            }

            Section("系统") {
                ForEach(SidebarItem.systemItems) { item in
                    Label(item.title, systemImage: item.symbol)
                        .tag(item)
                }
            }
        }
        .listStyle(.sidebar)
        .navigationTitle("MH3U")
        .safeAreaInset(edge: .top, spacing: 0) {
            SidebarBrandHeader()
        }
        .safeAreaInset(edge: .bottom, spacing: 0) {
            SidebarFooter()
                .padding(.horizontal, 12)
                .padding(.bottom, 12)
                .padding(.top, 6)
        }
    }
}

private struct SidebarBrandHeader: View {
    var body: some View {
        HStack(spacing: 10) {
            Image(nsImage: NSApp.applicationIconImage)
                .resizable()
                .interpolation(.high)
                .frame(width: 36, height: 36)
            VStack(alignment: .leading, spacing: 1) {
                Text(AppInfo.name)
                    .font(.headline)
                    .lineLimit(1)
                Text("v\(AppInfo.version) · 简体中文")
                    .font(.caption)
                    .foregroundStyle(.secondary)
            }
            Spacer(minLength: 0)
        }
        .padding(.horizontal, 14)
        .padding(.top, 8)
        .padding(.bottom, 6)
    }
}

private struct SidebarFooter: View {
    @EnvironmentObject private var model: AppModel

    var body: some View {
        VStack(alignment: .leading, spacing: 6) {
            HStack(spacing: 7) {
                Circle()
                    .fill(model.hasSave ? Color.green : Color.secondary.opacity(0.6))
                    .frame(width: 7, height: 7)
                Text(model.hasSave ? "已读取存档" : "未读取存档")
                    .font(.callout.weight(.medium))
                Spacer(minLength: 0)
                Text(AppInfo.distribution.editionTitle)
                    .font(.caption2.weight(.medium))
                    .foregroundStyle(.secondary)
                    .padding(.horizontal, 6)
                    .padding(.vertical, 2)
                    .background(Color.primary.opacity(0.06), in: Capsule())
            }
            Text("原版 gocario · 汉化 / 跨平台 Resher")
                .font(.caption2)
                .foregroundStyle(.secondary)
                .lineLimit(1)
        }
        .padding(12)
        .frame(maxWidth: .infinity, alignment: .leading)
        .glassSurface(cornerRadius: 14)
    }
}

// MARK: - Detail container & toolbar

struct DetailContainer: View {
    @EnvironmentObject private var model: AppModel
    let item: SidebarItem

    var body: some View {
        Group {
            switch item {
            case .dashboard:
                DashboardView()
            case .character:
                CharacterEditorView()
            case .inventory:
                ItemGridView(container: .inventory)
            case .pouch:
                ItemGridView(container: .pouch)
            case .chest:
                ItemGridView(container: .chest)
            case .box:
                EquipmentBoxView()
            case .options:
                OptionsView()
            case .about:
                AboutView()
            }
        }
        .frame(maxWidth: .infinity, maxHeight: .infinity, alignment: .topLeading)
        .navigationTitle(item.title)
        .toolbar {
            ToolbarItemGroup(placement: .primaryAction) {
                Button {
                    model.presentOpenPanel()
                } label: {
                    Label("读取存档", systemImage: "folder")
                }
                .help("读取存档 (⌘O)")

                Button {
                    model.saveToCurrentFile()
                } label: {
                    Label("保存存档", systemImage: "square.and.arrow.down")
                }
                .disabled(!model.hasSave)
                .help("保存存档 (⌘S)")

                Menu {
                    Button("另存为…") {
                        model.presentSavePanel()
                    }
                    .disabled(!model.hasSave)
                    Divider()
                    Button("选项…") {
                        model.selectedSidebar = .options
                    }
                    Button("关于 \(AppInfo.name)") {
                        model.selectedSidebar = .about
                    }
                } label: {
                    Label("更多", systemImage: "ellipsis.circle")
                }
                .help("更多操作")
            }
        }
    }
}

// MARK: - Toast

struct ToastBanner: View {
    let message: String

    var body: some View {
        HStack(spacing: 8) {
            Image(systemName: "checkmark.circle.fill")
                .foregroundStyle(Color.green)
            Text(message)
                .font(.callout.weight(.medium))
                .lineLimit(2)
        }
        .padding(.horizontal, 16)
        .padding(.vertical, 10)
        .capsuleSurface()
        .shadow(color: .black.opacity(0.12), radius: 12, y: 4)
    }
}
