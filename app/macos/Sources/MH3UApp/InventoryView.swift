import SwiftUI

struct ItemGridView: View {
    @EnvironmentObject private var model: AppModel
    let container: ItemContainer

    @State private var page = 0
    @State private var editingTarget: ItemEditTarget?

    private var columns: [GridItem] {
        let count = container.columns
        let spacing: CGFloat = container == .chest ? 7 : 10
        let minimum: CGFloat = container == .chest ? 40 : 110
        return Array(repeating: GridItem(.flexible(minimum: minimum), spacing: spacing), count: count)
    }

    var body: some View {
        if model.save == nil {
            NoSaveView(message: "请先读取 3DS / Wii U 存档中的 user1、user2 或 user3 文件，再编辑背包与物品箱。")
                .pageBackground()
        } else {
            VStack(spacing: 0) {
                SubtitleBar(container.subtitle) {
                    PagePicker(page: $page, count: container.pageCount)
                }

                ScrollView {
                    LazyVGrid(columns: columns, spacing: container == .chest ? 7 : 10) {
                        ForEach(0..<container.slotsPerPage, id: \.self) { index in
                            let slot = slot(at: index)
                            if container == .chest {
                                ChestSlotTile(
                                    slot: slot,
                                    index: index,
                                    name: model.datasets.itemName(slot.id),
                                    tooltip: model.datasets.itemTooltip(slot.id)
                                ) {
                                    editingTarget = ItemEditTarget(container: container, page: page, index: index)
                                }
                            } else {
                                BagSlotTile(
                                    slot: slot,
                                    index: index,
                                    name: model.datasets.itemName(slot.id),
                                    tooltip: model.datasets.itemTooltip(slot.id)
                                ) {
                                    editingTarget = ItemEditTarget(container: container, page: page, index: index)
                                }
                            }
                        }
                    }
                    .padding(.horizontal, AppTheme.pagePadding)
                    .padding(.top, 8)
                    .padding(.bottom, 24)
                }
            }
            .pageBackground()
            .sheet(item: $editingTarget) { target in
                if let slot = model.itemSlot(target) {
                    ItemEditorSheet(
                        slot: slot,
                        items: model.datasets.items,
                        context: target.contextDescription
                    ) { newSlot in
                        model.setItem(newSlot, for: target)
                    }
                }
            }
        }
    }

    private func slot(at index: Int) -> ItemSlot {
        guard let save = model.save else { return ItemSlot() }
        switch container {
        case .inventory:
            return save.inventory[safe: page]?[safe: index] ?? ItemSlot()
        case .pouch:
            return save.pouch[safe: page]?[safe: index] ?? ItemSlot()
        case .chest:
            return save.chest[safe: page]?[safe: index] ?? ItemSlot()
        }
    }
}

// MARK: - Slot tiles

private struct BagSlotTile: View {
    let slot: ItemSlot
    let index: Int
    let name: String?
    let tooltip: String
    let action: () -> Void
    @State private var hovering = false

    var body: some View {
        Button(action: action) {
            HStack(spacing: 10) {
                ZStack {
                    RoundedRectangle(cornerRadius: 10, style: .continuous)
                        .fill(slot.id == 0 ? Color.primary.opacity(0.06) : Color.accentColor.opacity(0.14))
                    Text(slot.id == 0 ? "—" : "\(slot.id)")
                        .font(.system(size: slot.id == 0 ? 16 : 17, weight: .bold, design: .rounded))
                        .monospacedDigit()
                        .foregroundStyle(slot.id == 0 ? Color.secondary : Color.accentColor)
                        .lineLimit(1)
                        .minimumScaleFactor(0.6)
                        .padding(.horizontal, 3)
                }
                .frame(width: 46, height: 46)

                VStack(alignment: .leading, spacing: 2) {
                    Text(slot.id == 0 ? "（空）" : (name ?? "未知道具"))
                        .font(.callout.weight(.medium))
                        .lineLimit(1)
                    Text("ID \(slot.id) · 数量 \(slot.count)")
                        .font(.caption)
                        .foregroundStyle(.secondary)
                        .monospacedDigit()
                }
                Spacer(minLength: 0)
                Text("\(index + 1)")
                    .font(.caption2.weight(.medium))
                    .foregroundStyle(.tertiary)
            }
            .padding(.horizontal, 12)
            .padding(.vertical, 10)
            .frame(maxWidth: .infinity, alignment: .leading)
            .background(Color(nsColor: .controlBackgroundColor), in: RoundedRectangle(cornerRadius: 12, style: .continuous))
            .overlay(
                RoundedRectangle(cornerRadius: 12, style: .continuous)
                    .strokeBorder(hovering ? Color.accentColor : Color.primary.opacity(0.08), lineWidth: hovering ? 1.5 : 1)
            )
            .scaleEffect(hovering ? 1.012 : 1.0)
            .animation(.easeOut(duration: 0.12), value: hovering)
        }
        .buttonStyle(.plain)
        .help(tooltip)
        .onHover { hovering = $0 }
    }
}

private struct ChestSlotTile: View {
    let slot: ItemSlot
    let index: Int
    let name: String?
    let tooltip: String
    let action: () -> Void
    @State private var hovering = false

    var body: some View {
        Button(action: action) {
            ZStack(alignment: .topLeading) {
                RoundedRectangle(cornerRadius: 10, style: .continuous)
                    .fill(Color(nsColor: .controlBackgroundColor))
                    .overlay(
                        RoundedRectangle(cornerRadius: 10, style: .continuous)
                            .strokeBorder(hovering ? Color.accentColor : Color.primary.opacity(0.08), lineWidth: hovering ? 1.5 : 1)
                    )

                VStack(spacing: 1) {
                    Text(slot.id == 0 ? "—" : "\(slot.id)")
                        .font(.system(size: 13, weight: .semibold, design: .rounded))
                        .monospacedDigit()
                        .foregroundStyle(slot.id == 0 ? Color.secondary.opacity(0.55) : Color.primary)
                        .lineLimit(1)
                        .minimumScaleFactor(0.6)
                    if slot.id != 0, let name, !name.isEmpty {
                        Text(name)
                            .font(.system(size: 8))
                            .foregroundStyle(.secondary)
                            .lineLimit(1)
                            .truncationMode(.tail)
                    }
                }
                .padding(.horizontal, 3)
                .frame(maxWidth: .infinity, maxHeight: .infinity)

                Text("\(index + 1)")
                    .font(.system(size: 8, weight: .medium))
                    .foregroundStyle(.tertiary)
                    .padding(4)

                if slot.id != 0, slot.count > 0 {
                    Text("×\(slot.count)")
                        .font(.system(size: 8, weight: .semibold))
                        .monospacedDigit()
                        .foregroundStyle(.secondary)
                        .frame(maxWidth: .infinity, maxHeight: .infinity, alignment: .bottomTrailing)
                        .padding(3)
                }
            }
            .frame(height: 54)
            .scaleEffect(hovering ? 1.04 : 1.0)
            .animation(.easeOut(duration: 0.12), value: hovering)
        }
        .buttonStyle(.plain)
        .help(tooltip)
        .onHover { hovering = $0 }
    }
}

// MARK: - Item editor sheet

struct ItemEditorSheet: View {
    @Environment(\.dismiss) private var dismiss

    let items: [DatasetEntry]
    let context: String
    let onSave: (ItemSlot) -> Void

    @State private var selectedID: Int
    @State private var count: Int

    init(slot: ItemSlot, items: [DatasetEntry], context: String, onSave: @escaping (ItemSlot) -> Void) {
        self.items = items
        self.context = context
        self.onSave = onSave
        _selectedID = State(initialValue: Int(slot.id))
        _count = State(initialValue: Int(slot.count))
    }

    var body: some View {
        SheetScaffold(
            title: "编辑道具",
            subtitle: context,
            systemImage: "shippingbox"
        ) {
            Form {
                Section("道具") {
                    Picker("道具名称", selection: $selectedID) {
                        ForEach(Datasets.pickerOptions(items, current: UInt32(clamping: selectedID), includeZero: true)) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    LabeledContent("道具 ID") {
                        Text("\(selectedID)")
                            .monospacedDigit()
                            .foregroundStyle(.secondary)
                    }
                    LabeledContent("数量") {
                        NumberField(value: $count, range: 0...65535)
                            .frame(width: 150)
                    }
                }
            }
            .formStyle(.grouped)
        } actions: {
            Button("取消") {
                dismiss()
            }
            .keyboardShortcut(.cancelAction)

            Button("保存") {
                let newSlot = ItemSlot(id: UInt16(clamping: selectedID), count: UInt16(clamping: count))
                onSave(newSlot)
                dismiss()
            }
            .keyboardShortcut(.defaultAction)
            .prominentGlassButton()
        }
        .frame(width: 540, height: 330)
    }
}
