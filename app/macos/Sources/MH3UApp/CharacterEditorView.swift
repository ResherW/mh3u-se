import SwiftUI

struct CharacterEditorView: View {
    @EnvironmentObject private var model: AppModel

    var body: some View {
        if model.save == nil {
            NoSaveView(message: "请先读取 3DS / Wii U 存档中的 user1、user2 或 user3 文件，再编辑角色信息。")
                .pageBackground()
        } else {
            VStack(spacing: 0) {
                SubtitleBar("修改猎人的名字、外观、金钱、声线与莫加点数。角色名上限为 10 字节（约 3 个汉字或 10 个英文字符）。")
                Form {
                    Section {
                        LabeledContent("名字") {
                            HStack(spacing: 8) {
                                TextField("角色名字", text: nameBinding)
                                    .textFieldStyle(.roundedBorder)
                                    .frame(width: 200)
                                Text("\(model.characterDraft.name.utf8ByteCount) / \(SaveData.nameByteLimit) 字节")
                                    .font(.caption)
                                    .foregroundStyle(.secondary)
                                    .monospacedDigit()
                            }
                        }
                        Picker("性别", selection: $model.characterDraft.sex) {
                            ForEach(Datasets.pickerOptions(model.datasets.sexs, current: model.characterDraft.sex)) { entry in
                                Text(entry.displayName).tag(entry.id)
                            }
                        }
                        Picker("脸型", selection: $model.characterDraft.face) {
                            ForEach(Datasets.pickerOptions(model.datasets.faces, current: model.characterDraft.face)) { entry in
                                Text(entry.displayName).tag(entry.id)
                            }
                        }
                        Picker("发型", selection: $model.characterDraft.hair) {
                            ForEach(Datasets.pickerOptions(model.datasets.hairs, current: model.characterDraft.hair)) { entry in
                                Text(entry.displayName).tag(entry.id)
                            }
                        }
                        Picker("声线", selection: $model.characterDraft.voice) {
                            ForEach(Datasets.pickerOptions(model.datasets.voices, current: model.characterDraft.voice)) { entry in
                                Text(entry.displayName).tag(entry.id)
                            }
                        }
                    } header: {
                        Text("猎人信息")
                    } footer: {
                        Text("角色名以 UTF-8 写入存档，最多 10 字节；超出部分会自动截断。")
                    }

                    Section("资源") {
                        LabeledContent("持有金钱") {
                            NumberField(value: $model.characterDraft.money, range: 0...0x0FFFFFFF, suffix: "z")
                        }
                        LabeledContent("莫加点数") {
                            NumberField(value: $model.characterDraft.mogapoint, range: 0...0x0FFFFFFF, suffix: "pt")
                        }
                    }
                }
                .formStyle(.grouped)

                Divider()
                HStack(spacing: 10) {
                    if model.hasCharacterChanges {
                        Label("有未应用的更改", systemImage: "pencil.circle.fill")
                            .font(.caption)
                            .foregroundStyle(.orange)
                    }
                    Spacer()
                    Button("还原") {
                        model.resetCharacterDraft()
                    }
                    .disabled(!model.hasCharacterChanges)

                    Button("保存更改") {
                        model.commitCharacterDraft()
                    }
                    .prominentGlassButton()
                    .disabled(!model.hasCharacterChanges)
                }
                .padding(.horizontal, 20)
                .padding(.vertical, 12)
            }
            .pageBackground()
        }
    }

    private var nameBinding: Binding<String> {
        Binding(
            get: { model.characterDraft.name },
            set: { model.characterDraft.name = String(utf8Truncated: $0, maxBytes: SaveData.nameByteLimit) }
        )
    }
}
