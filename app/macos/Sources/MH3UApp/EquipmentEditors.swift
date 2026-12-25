import SwiftUI

// MARK: - Equipment box grid

struct EquipmentBoxView: View {
    @EnvironmentObject private var model: AppModel

    @State private var page = 0
    @State private var editingTarget: EquipmentEditTarget?

    private let columns = Array(repeating: GridItem(.flexible(minimum: 40), spacing: 7), count: 10)

    var body: some View {
        if model.save == nil {
            NoSaveView(message: "请先读取 3DS / Wii U 存档中的 user1、user2 或 user3 文件，再编辑装备箱。")
                .pageBackground()
        } else {
            VStack(spacing: 0) {
                SubtitleBar("点击格子可编辑对应装备；装备箱共 10 页 × 100 格。") {
                    PagePicker(page: $page, count: 10)
                }

                ScrollView {
                    LazyVGrid(columns: columns, spacing: 7) {
                        ForEach(0..<100, id: \.self) { index in
                            let slot = slot(at: index)
                            EquipmentSlotTile(
                                slot: slot,
                                index: index,
                                typeName: model.datasets.equipmentTypeName(slot.equipmentType),
                                tooltip: model.datasets.equipmentTooltip(slot)
                            ) {
                                editingTarget = EquipmentEditTarget(page: page, index: index)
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
                if let slot = model.equipmentSlot(target) {
                    EquipmentEditorSheet(
                        target: target,
                        initial: slot,
                        datasets: model.datasets
                    ) { newSlot in
                        model.setEquipment(newSlot, for: target)
                    }
                }
            }
        }
    }

    private func slot(at index: Int) -> EquipmentSlot {
        model.save?.box[safe: page]?[safe: index] ?? EquipmentSlot()
    }
}

private struct EquipmentSlotTile: View {
    let slot: EquipmentSlot
    let index: Int
    let typeName: String?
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
                    Text(primaryLabel)
                        .font(.system(size: 13, weight: .semibold, design: .rounded))
                        .monospacedDigit()
                        .foregroundStyle(isEmpty ? Color.secondary.opacity(0.55) : Color.primary)
                        .lineLimit(1)
                        .minimumScaleFactor(0.6)
                    if !isEmpty, let typeName, !typeName.isEmpty {
                        Text(typeName)
                            .font(.system(size: 8))
                            .foregroundStyle(.secondary)
                            .lineLimit(1)
                    }
                }
                .padding(.horizontal, 3)
                .frame(maxWidth: .infinity, maxHeight: .infinity)

                Text("\(index + 1)")
                    .font(.system(size: 8, weight: .medium))
                    .foregroundStyle(.tertiary)
                    .padding(4)
            }
            .frame(height: 54)
            .scaleEffect(hovering ? 1.04 : 1.0)
            .animation(.easeOut(duration: 0.12), value: hovering)
        }
        .buttonStyle(.plain)
        .help(tooltip)
        .onHover { hovering = $0 }
    }

    private var isEmpty: Bool {
        slot.equipmentType == 0
    }

    private var primaryLabel: String {
        if isEmpty { return "—" }
        return slot.identifier == 0 ? "—" : "\(slot.identifier)"
    }
}

// MARK: - Equipment editor dispatcher

struct EquipmentEditorSheet: View {
    let target: EquipmentEditTarget
    let initial: EquipmentSlot
    let datasets: Datasets
    let onSave: (EquipmentSlot) -> Void

    var body: some View {
        switch initial.kind {
        case .armor:
            ArmorEditorSheet(
                initial: ArmorData(bytes: initial.bytes),
                datasets: datasets,
                context: target.contextDescription,
                onSave: onSave
            )
        case .charm:
            CharmEditorSheet(
                initial: CharmData(bytes: initial.bytes),
                datasets: datasets,
                context: target.contextDescription,
                onSave: onSave
            )
        case .weapon:
            WeaponEditorSheet(
                initial: WeaponData(bytes: initial.bytes),
                datasets: datasets,
                context: target.contextDescription,
                onSave: onSave
            )
        case .none, .raw:
            RawEquipmentEditorSheet(
                initial: initial,
                datasets: datasets,
                context: target.contextDescription,
                onSave: onSave
            )
        }
    }
}

// MARK: - Armor editor

struct ArmorEditorSheet: View {
    @Environment(\.dismiss) private var dismiss

    let datasets: Datasets
    let context: String
    let onSave: (EquipmentSlot) -> Void

    @State private var equipmentType: Int
    @State private var upgradeLevel: Int
    @State private var identifier: Int
    @State private var foo31: Int
    @State private var blueComponent: Int
    @State private var greenComponent: Int
    @State private var redComponent: Int
    @State private var firstJewel: Int
    @State private var secondJewel: Int
    @State private var thirdJewel: Int
    @State private var foo81: Int
    @State private var foo82: Int

    init(initial: ArmorData, datasets: Datasets, context: String, onSave: @escaping (EquipmentSlot) -> Void) {
        self.datasets = datasets
        self.context = context
        self.onSave = onSave
        _equipmentType = State(initialValue: Int(initial.equipmentType))
        _upgradeLevel = State(initialValue: Int(initial.upgradeLevel))
        _identifier = State(initialValue: Int(initial.identifier))
        _foo31 = State(initialValue: Int(initial.foo31))
        _blueComponent = State(initialValue: Int(initial.blueComponent))
        _greenComponent = State(initialValue: Int(initial.greenComponent))
        _redComponent = State(initialValue: Int(initial.redComponent))
        _firstJewel = State(initialValue: Int(initial.firstJewelIdentifier))
        _secondJewel = State(initialValue: Int(initial.secondJewelIdentifier))
        _thirdJewel = State(initialValue: Int(initial.thirdJewelIdentifier))
        _foo81 = State(initialValue: Int(initial.foo81))
        _foo82 = State(initialValue: Int(initial.foo82))
    }

    var body: some View {
        SheetScaffold(
            title: "单件防具编辑",
            subtitle: context,
            systemImage: "tshirt"
        ) {
            Form {
                Section("防具信息") {
                    Picker("装备类型", selection: $equipmentType) {
                        ForEach(datasets.typePickerOptions(allowed: Datasets.armorTypeIDs, current: UInt32(equipmentType))) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    .onChange(of: equipmentType) { oldValue, newValue in
                        if oldValue != newValue {
                            identifier = 0
                        }
                    }
                    Picker("装备名称", selection: $identifier) {
                        ForEach(Datasets.pickerOptions(
                            datasets.equipmentDataset(for: UInt8(clamping: equipmentType)),
                            current: UInt32(identifier),
                            includeZero: true
                        )) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    LabeledContent("强化等级") {
                        NumberField(value: $upgradeLevel, range: 0...255)
                    }
                }

                Section("装饰珠") {
                    Picker("第 1 装饰珠", selection: $firstJewel) {
                        ForEach(Datasets.pickerOptions(datasets.jewels, current: UInt32(firstJewel), includeZero: true)) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    Picker("第 2 装饰珠", selection: $secondJewel) {
                        ForEach(Datasets.pickerOptions(datasets.jewels, current: UInt32(secondJewel), includeZero: true)) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    Picker("第 3 装饰珠", selection: $thirdJewel) {
                        ForEach(Datasets.pickerOptions(datasets.jewels, current: UInt32(thirdJewel), includeZero: true)) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                }

                Section("颜色分量") {
                    LabeledContent("红色分量") { NumberField(value: $redComponent, range: 0...255) }
                    LabeledContent("绿色分量") { NumberField(value: $greenComponent, range: 0...255) }
                    LabeledContent("蓝色分量") { NumberField(value: $blueComponent, range: 0...255) }
                }

                Section("高级字段") {
                    LabeledContent("未知 1") { NumberField(value: $foo31, range: 0...255) }
                    LabeledContent("未知 2") { NumberField(value: $foo81, range: 0...255) }
                    LabeledContent("未知 3") { NumberField(value: $foo82, range: 0...255) }
                }
            }
            .formStyle(.grouped)
        } actions: {
            Button("取消") { dismiss() }
                .keyboardShortcut(.cancelAction)
            Button("保存") { save() }
                .keyboardShortcut(.defaultAction)
                .prominentGlassButton()
        }
        .frame(width: 680, height: 620)
    }

    private func save() {
        var data = ArmorData()
        data.equipmentType = UInt8(clamping: equipmentType)
        data.upgradeLevel = UInt8(clamping: upgradeLevel)
        data.identifier = UInt16(clamping: identifier)
        data.foo31 = UInt8(clamping: foo31)
        data.blueComponent = UInt8(clamping: blueComponent)
        data.greenComponent = UInt8(clamping: greenComponent)
        data.redComponent = UInt8(clamping: redComponent)
        data.firstJewelIdentifier = UInt16(clamping: firstJewel)
        data.secondJewelIdentifier = UInt16(clamping: secondJewel)
        data.thirdJewelIdentifier = UInt16(clamping: thirdJewel)
        data.foo81 = UInt8(clamping: foo81)
        data.foo82 = UInt8(clamping: foo82)
        onSave(EquipmentSlot(bytes: data.encoded()))
        dismiss()
    }
}

// MARK: - Weapon editor

struct WeaponEditorSheet: View {
    @Environment(\.dismiss) private var dismiss

    let datasets: Datasets
    let context: String
    let onSave: (EquipmentSlot) -> Void

    @State private var equipmentType: Int
    @State private var foo12: Int
    @State private var identifier: Int
    @State private var foo31: Int
    @State private var foo32: Int
    @State private var foo41: Int
    @State private var foo42: Int
    @State private var firstJewel: Int
    @State private var secondJewel: Int
    @State private var thirdJewel: Int
    @State private var foo81: Int
    @State private var foo82: Int

    init(initial: WeaponData, datasets: Datasets, context: String, onSave: @escaping (EquipmentSlot) -> Void) {
        self.datasets = datasets
        self.context = context
        self.onSave = onSave
        _equipmentType = State(initialValue: Int(initial.equipmentType))
        _foo12 = State(initialValue: Int(initial.foo12))
        _identifier = State(initialValue: Int(initial.identifier))
        _foo31 = State(initialValue: Int(initial.foo31))
        _foo32 = State(initialValue: Int(initial.foo32))
        _foo41 = State(initialValue: Int(initial.foo41))
        _foo42 = State(initialValue: Int(initial.foo42))
        _firstJewel = State(initialValue: Int(initial.firstJewelIdentifier))
        _secondJewel = State(initialValue: Int(initial.secondJewelIdentifier))
        _thirdJewel = State(initialValue: Int(initial.thirdJewelIdentifier))
        _foo81 = State(initialValue: Int(initial.foo81))
        _foo82 = State(initialValue: Int(initial.foo82))
    }

    var body: some View {
        SheetScaffold(
            title: "单件武器编辑",
            subtitle: context,
            systemImage: "shield.lefthalf.filled"
        ) {
            Form {
                Section("武器信息") {
                    Picker("装备类型", selection: $equipmentType) {
                        ForEach(datasets.typePickerOptions(allowed: Datasets.weaponTypeIDs, current: UInt32(equipmentType))) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    .onChange(of: equipmentType) { oldValue, newValue in
                        if oldValue != newValue {
                            identifier = 0
                        }
                    }
                    Picker("武器名称", selection: $identifier) {
                        ForEach(Datasets.pickerOptions(
                            datasets.equipmentDataset(for: UInt8(clamping: equipmentType)),
                            current: UInt32(identifier),
                            includeZero: true
                        )) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    LabeledContent("未知 1") {
                        NumberField(value: $foo12, range: 0...255)
                    }
                }

                Section("装饰珠") {
                    Picker("第 1 装饰珠", selection: $firstJewel) {
                        ForEach(Datasets.pickerOptions(datasets.jewels, current: UInt32(firstJewel), includeZero: true)) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    Picker("第 2 装饰珠", selection: $secondJewel) {
                        ForEach(Datasets.pickerOptions(datasets.jewels, current: UInt32(secondJewel), includeZero: true)) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    Picker("第 3 装饰珠", selection: $thirdJewel) {
                        ForEach(Datasets.pickerOptions(datasets.jewels, current: UInt32(thirdJewel), includeZero: true)) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                }

                Section("高级字节字段") {
                    LabeledContent("未知 2") { NumberField(value: $foo31, range: 0...255) }
                    LabeledContent("未知 3") { NumberField(value: $foo32, range: 0...255) }
                    LabeledContent("未知 4") { NumberField(value: $foo41, range: 0...255) }
                    LabeledContent("未知 5") { NumberField(value: $foo42, range: 0...255) }
                    LabeledContent("未知 6") { NumberField(value: $foo81, range: 0...255) }
                    LabeledContent("未知 7") { NumberField(value: $foo82, range: 0...255) }
                }
            }
            .formStyle(.grouped)
        } actions: {
            Button("取消") { dismiss() }
                .keyboardShortcut(.cancelAction)
            Button("保存") { save() }
                .keyboardShortcut(.defaultAction)
                .prominentGlassButton()
        }
        .frame(width: 700, height: 620)
    }

    private func save() {
        var data = WeaponData()
        data.equipmentType = UInt8(clamping: equipmentType)
        data.foo12 = UInt8(clamping: foo12)
        data.identifier = UInt16(clamping: identifier)
        data.foo31 = UInt8(clamping: foo31)
        data.foo32 = UInt8(clamping: foo32)
        data.foo41 = UInt8(clamping: foo41)
        data.foo42 = UInt8(clamping: foo42)
        data.firstJewelIdentifier = UInt16(clamping: firstJewel)
        data.secondJewelIdentifier = UInt16(clamping: secondJewel)
        data.thirdJewelIdentifier = UInt16(clamping: thirdJewel)
        data.foo81 = UInt8(clamping: foo81)
        data.foo82 = UInt8(clamping: foo82)
        onSave(EquipmentSlot(bytes: data.encoded()))
        dismiss()
    }
}

// MARK: - Charm editor

struct CharmEditorSheet: View {
    @Environment(\.dismiss) private var dismiss

    let datasets: Datasets
    let context: String
    let onSave: (EquipmentSlot) -> Void

    @State private var equipmentType: Int
    @State private var slotsCount: Int
    @State private var identifier: Int
    @State private var firstSkill: Int
    @State private var firstSkillValue: Int
    @State private var secondSkill: Int
    @State private var secondSkillValue: Int
    @State private var firstJewel: Int
    @State private var secondJewel: Int
    @State private var thirdJewel: Int
    @State private var foo81: Int
    @State private var foo82: Int

    init(initial: CharmData, datasets: Datasets, context: String, onSave: @escaping (EquipmentSlot) -> Void) {
        self.datasets = datasets
        self.context = context
        self.onSave = onSave
        _equipmentType = State(initialValue: Int(initial.equipmentType))
        _slotsCount = State(initialValue: Int(initial.slotsCount))
        _identifier = State(initialValue: Int(initial.identifier))
        _firstSkill = State(initialValue: Int(initial.firstSkillIdentifier))
        _firstSkillValue = State(initialValue: Int(initial.firstSkillValue))
        _secondSkill = State(initialValue: Int(initial.secondSkillIdentifier))
        _secondSkillValue = State(initialValue: Int(initial.secondSkillValue))
        _firstJewel = State(initialValue: Int(initial.firstJewelIdentifier))
        _secondJewel = State(initialValue: Int(initial.secondJewelIdentifier))
        _thirdJewel = State(initialValue: Int(initial.thirdJewelIdentifier))
        _foo81 = State(initialValue: Int(initial.foo81))
        _foo82 = State(initialValue: Int(initial.foo82))
    }

    var body: some View {
        SheetScaffold(
            title: "单个护石编辑",
            subtitle: context,
            systemImage: "sparkles"
        ) {
            Form {
                Section("护石信息") {
                    Picker("装备类型", selection: $equipmentType) {
                        ForEach(datasets.typePickerOptions(allowed: Datasets.charmTypeIDs, current: UInt32(equipmentType))) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    Picker("护石名称", selection: $identifier) {
                        ForEach(Datasets.pickerOptions(datasets.charms, current: UInt32(identifier), includeZero: true)) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    LabeledContent("孔数") {
                        NumberField(value: $slotsCount, range: 0...255)
                    }
                }

                Section("护石技能") {
                    Picker("第 1 技能", selection: $firstSkill) {
                        ForEach(Datasets.pickerOptions(datasets.skills, current: UInt32(firstSkill), includeZero: true)) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    LabeledContent("第 1 技能值") {
                        NumberField(value: $firstSkillValue, range: 0...255)
                    }
                    Picker("第 2 技能", selection: $secondSkill) {
                        ForEach(Datasets.pickerOptions(datasets.skills, current: UInt32(secondSkill), includeZero: true)) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    LabeledContent("第 2 技能值") {
                        NumberField(value: $secondSkillValue, range: 0...255)
                    }
                }

                Section("装饰珠") {
                    Picker("第 1 装饰珠", selection: $firstJewel) {
                        ForEach(Datasets.pickerOptions(datasets.jewels, current: UInt32(firstJewel), includeZero: true)) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    Picker("第 2 装饰珠", selection: $secondJewel) {
                        ForEach(Datasets.pickerOptions(datasets.jewels, current: UInt32(secondJewel), includeZero: true)) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    Picker("第 3 装饰珠", selection: $thirdJewel) {
                        ForEach(Datasets.pickerOptions(datasets.jewels, current: UInt32(thirdJewel), includeZero: true)) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                }

                Section("高级字段") {
                    LabeledContent("未知 1") { NumberField(value: $foo81, range: 0...255) }
                    LabeledContent("未知 2") { NumberField(value: $foo82, range: 0...255) }
                }
            }
            .formStyle(.grouped)
        } actions: {
            Button("取消") { dismiss() }
                .keyboardShortcut(.cancelAction)
            Button("保存") { save() }
                .keyboardShortcut(.defaultAction)
                .prominentGlassButton()
        }
        .frame(width: 720, height: 680)
    }

    private func save() {
        var data = CharmData()
        data.equipmentType = UInt8(clamping: equipmentType)
        data.slotsCount = UInt8(clamping: slotsCount)
        data.identifier = UInt16(clamping: identifier)
        data.firstSkillIdentifier = UInt8(clamping: firstSkill)
        data.firstSkillValue = UInt8(clamping: firstSkillValue)
        data.secondSkillIdentifier = UInt8(clamping: secondSkill)
        data.secondSkillValue = UInt8(clamping: secondSkillValue)
        data.firstJewelIdentifier = UInt16(clamping: firstJewel)
        data.secondJewelIdentifier = UInt16(clamping: secondJewel)
        data.thirdJewelIdentifier = UInt16(clamping: thirdJewel)
        data.foo81 = UInt8(clamping: foo81)
        data.foo82 = UInt8(clamping: foo82)
        onSave(EquipmentSlot(bytes: data.encoded()))
        dismiss()
    }
}

// MARK: - Raw 16-byte equipment editor

struct RawEquipmentEditorSheet: View {
    @Environment(\.dismiss) private var dismiss

    let datasets: Datasets
    let context: String
    let onSave: (EquipmentSlot) -> Void

    @State private var equipmentType: Int
    @State private var byteValues: [Int]

    init(initial: EquipmentSlot, datasets: Datasets, context: String, onSave: @escaping (EquipmentSlot) -> Void) {
        self.datasets = datasets
        self.context = context
        self.onSave = onSave
        let bytes = initial.bytes
        _equipmentType = State(initialValue: Int(bytes[0]))
        _byteValues = State(initialValue: bytes.map { Int($0) })
    }

    var body: some View {
        SheetScaffold(
            title: "单件装备通用编辑",
            subtitle: "\(context)\n直接编辑装备的 16 个原始字节（高级操作，请谨慎修改）。",
            systemImage: "square.grid.3x3"
        ) {
            Form {
                Section("装备类型") {
                    Picker("类型", selection: $equipmentType) {
                        ForEach(Datasets.pickerOptions(datasets.equipmentTypes, current: UInt32(equipmentType), includeZero: true)) { entry in
                            Text(entry.displayName).tag(Int(entry.id))
                        }
                    }
                    LabeledContent("当前识别") {
                        Text(previewName)
                            .foregroundStyle(.secondary)
                    }
                }

                Section("原始字节（高级）") {
                    LazyVGrid(columns: Array(repeating: GridItem(.flexible(), spacing: 10), count: 5), spacing: 10) {
                        ForEach(1..<16, id: \.self) { index in
                            VStack(alignment: .leading, spacing: 3) {
                                Text("字节 \(index)")
                                    .font(.caption)
                                    .foregroundStyle(.secondary)
                                TextField("", value: byteBinding(index), format: .number)
                                    .textFieldStyle(.roundedBorder)
                                    .multilineTextAlignment(.trailing)
                                    .monospacedDigit()
                            }
                        }
                    }
                    .padding(.vertical, 4)
                }
            }
            .formStyle(.grouped)
        } actions: {
            Button("取消") { dismiss() }
                .keyboardShortcut(.cancelAction)
            Button("保存") { save() }
                .keyboardShortcut(.defaultAction)
                .prominentGlassButton()
        }
        .frame(width: 720, height: 480)
    }

    private var previewBytes: [UInt8] {
        var values = byteValues.map { UInt8(clamping: $0) }
        values[0] = UInt8(clamping: equipmentType)
        return values
    }

    private var previewName: String {
        datasets.equipmentName(EquipmentSlot(bytes: previewBytes))
    }

    private func byteBinding(_ index: Int) -> Binding<Int> {
        Binding(
            get: { byteValues[safe: index] ?? 0 },
            set: { newValue in
                if byteValues.indices.contains(index) {
                    byteValues[index] = min(max(newValue, 0), 255)
                }
            }
        )
    }

    private func save() {
        onSave(EquipmentSlot(bytes: previewBytes))
        dismiss()
    }
}
