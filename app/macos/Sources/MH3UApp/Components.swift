import SwiftUI

// MARK: - Glass card container

struct GlassCard<Content: View>: View {
    var padding: CGFloat = AppTheme.cardPadding
    var cornerRadius: CGFloat = AppTheme.cardRadius
    let content: Content

    init(padding: CGFloat = AppTheme.cardPadding,
         cornerRadius: CGFloat = AppTheme.cardRadius,
         @ViewBuilder content: () -> Content) {
        self.padding = padding
        self.cornerRadius = cornerRadius
        self.content = content()
    }

    var body: some View {
        VStack(alignment: .leading, spacing: 14) {
            content
        }
        .padding(padding)
        .frame(maxWidth: .infinity, alignment: .leading)
        .glassSurface(cornerRadius: cornerRadius)
    }
}

struct CardHeader: View {
    let title: String
    var systemImage: String? = nil

    var body: some View {
        HStack(spacing: 8) {
            if let systemImage {
                Image(systemName: systemImage)
                    .font(.system(size: 14, weight: .semibold))
                    .foregroundStyle(Color.accentColor)
            }
            Text(title)
                .font(.headline)
            Spacer(minLength: 0)
        }
    }
}

// MARK: - Status badge

struct StatusBadge: View {
    let loaded: Bool

    var body: some View {
        HStack(spacing: 6) {
            Circle()
                .fill(loaded ? Color.green : Color.secondary)
                .frame(width: 7, height: 7)
            Text(loaded ? "已读取存档" : "未读取存档")
                .font(.caption.weight(.semibold))
        }
        .padding(.horizontal, 12)
        .padding(.vertical, 6)
        .capsuleSurface(tint: loaded ? Color.green.opacity(0.18) : nil)
    }
}

// MARK: - Key/value row

struct InfoRow: View {
    let label: String
    let value: String
    var monospaced: Bool = false

    var body: some View {
        HStack(alignment: .firstTextBaseline, spacing: 12) {
            Text(label)
                .font(.callout)
                .foregroundStyle(.secondary)
                .frame(width: 86, alignment: .leading)
            Text(value)
                .font(monospaced ? .system(.callout, design: .monospaced) : .callout)
                .textSelection(.enabled)
                .frame(maxWidth: .infinity, alignment: .leading)
                .fixedSize(horizontal: false, vertical: true)
        }
    }
}

// MARK: - Number field with stepper

struct NumberField: View {
    @Binding var value: Int
    let range: ClosedRange<Int>
    var suffix: String? = nil

    var body: some View {
        HStack(spacing: 6) {
            TextField("", value: Binding(
                get: { value },
                set: { newValue in
                    value = min(max(newValue, range.lowerBound), range.upperBound)
                }
            ), format: .number)
                .multilineTextAlignment(.trailing)
                .monospacedDigit()
                .textFieldStyle(.roundedBorder)
                .frame(width: 92)
            Stepper("", value: Binding(
                get: { value },
                set: { newValue in
                    value = min(max(newValue, range.lowerBound), range.upperBound)
                }
            ), in: range)
                .labelsHidden()
            if let suffix {
                Text(suffix)
                    .font(.callout)
                    .foregroundStyle(.secondary)
                    .frame(minWidth: 14, alignment: .leading)
            }
        }
    }
}

// MARK: - Page picker for inventory / chest pages

struct PagePicker: View {
    @Binding var page: Int
    let count: Int

    var body: some View {
        HStack(spacing: 10) {
            Text("页码")
                .font(.caption)
                .foregroundStyle(.secondary)
            Picker("页码", selection: $page) {
                ForEach(0..<count, id: \.self) { index in
                    Text("\(index + 1)").tag(index)
                }
            }
            .pickerStyle(.segmented)
            .labelsHidden()
            .frame(width: min(CGFloat(count) * 46, 500))
            Text("第 \(page + 1) / \(count) 页")
                .font(.caption)
                .foregroundStyle(.secondary)
                .monospacedDigit()
        }
    }
}

// MARK: - Sheet scaffold (ContentDialog-like macOS sheet)

struct SheetScaffold<Content: View, Actions: View>: View {
    let title: String
    let subtitle: String
    let systemImage: String
    let content: Content
    let actions: Actions

    init(title: String,
         subtitle: String,
         systemImage: String,
         @ViewBuilder content: () -> Content,
         @ViewBuilder actions: () -> Actions) {
        self.title = title
        self.subtitle = subtitle
        self.systemImage = systemImage
        self.content = content()
        self.actions = actions()
    }

    var body: some View {
        VStack(spacing: 0) {
            HStack(alignment: .top, spacing: 14) {
                Image(systemName: systemImage)
                    .font(.system(size: 22, weight: .semibold))
                    .foregroundStyle(Color.accentColor)
                    .frame(width: 44, height: 44)
                    .glassSurface(cornerRadius: 12)
                VStack(alignment: .leading, spacing: 3) {
                    Text(title)
                        .font(.title3.weight(.semibold))
                    Text(subtitle)
                        .font(.callout)
                        .foregroundStyle(.secondary)
                        .fixedSize(horizontal: false, vertical: true)
                }
                Spacer(minLength: 0)
            }
            .padding(.horizontal, 22)
            .padding(.top, 20)
            .padding(.bottom, 12)

            content
                .frame(maxWidth: .infinity, maxHeight: .infinity)

            Divider()

            HStack(spacing: 10) {
                Spacer()
                actions
            }
            .padding(.horizontal, 22)
            .padding(.vertical, 14)
        }
        .background(Color(nsColor: .windowBackgroundColor))
    }
}

// MARK: - Empty state when no save is loaded

struct NoSaveView: View {
    @EnvironmentObject private var model: AppModel
    let message: String

    var body: some View {
        VStack(spacing: 14) {
            Image(systemName: "doc.badge.plus")
                .font(.system(size: 42, weight: .regular))
                .foregroundStyle(.secondary)
            Text("尚未读取存档")
                .font(.title3.weight(.semibold))
            Text(message)
                .font(.callout)
                .foregroundStyle(.secondary)
                .multilineTextAlignment(.center)
                .frame(maxWidth: 440)
            Button {
                model.presentOpenPanel()
            } label: {
                Label("读取存档…", systemImage: "folder")
                    .frame(minWidth: 120)
            }
            .prominentGlassButton()
            .padding(.top, 4)
        }
        .frame(maxWidth: .infinity, maxHeight: .infinity)
        .padding(40)
    }
}

// MARK: - Subtitle bar shared by detail pages

struct SubtitleBar<Trailing: View>: View {
    let subtitle: String
    let trailing: Trailing

    init(_ subtitle: String, @ViewBuilder trailing: () -> Trailing) {
        self.subtitle = subtitle
        self.trailing = trailing()
    }

    var body: some View {
        HStack(alignment: .center, spacing: 12) {
            Text(subtitle)
                .font(.callout)
                .foregroundStyle(.secondary)
                .fixedSize(horizontal: false, vertical: true)
            Spacer(minLength: 8)
            trailing
        }
        .padding(.horizontal, AppTheme.pagePadding)
        .padding(.top, 16)
        .padding(.bottom, 8)
    }
}

extension SubtitleBar where Trailing == EmptyView {
    init(_ subtitle: String) {
        self.init(subtitle) { EmptyView() }
    }
}
