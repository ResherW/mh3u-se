import AppKit
import SwiftUI

enum AppTheme {
    static let cardRadius: CGFloat = 18
    static let controlRadius: CGFloat = 10
    static let pagePadding: CGFloat = 24
    static let cardPadding: CGFloat = 20
}

@available(macOS 26.0, *)
private func resolvedGlass(tint: Color?, interactive: Bool) -> Glass {
    var glass: Glass = .regular
    if let tint {
        glass = glass.tint(tint)
    }
    if interactive {
        glass = glass.interactive()
    }
    return glass
}

extension View {
    /// Native Liquid Glass surface on macOS 26/27, with a material fallback for older Intel Macs.
    @ViewBuilder
    func glassSurface(cornerRadius: CGFloat = AppTheme.cardRadius,
                      tint: Color? = nil,
                      interactive: Bool = false) -> some View {
        if #available(macOS 26.0, *) {
            self.glassEffect(
                resolvedGlass(tint: tint, interactive: interactive),
                in: RoundedRectangle(cornerRadius: cornerRadius, style: .continuous)
            )
        } else {
            self
                .background(.regularMaterial, in: RoundedRectangle(cornerRadius: cornerRadius, style: .continuous))
                .overlay(
                    RoundedRectangle(cornerRadius: cornerRadius, style: .continuous)
                        .strokeBorder(Color.primary.opacity(0.08), lineWidth: 1)
                )
        }
    }

    @ViewBuilder
    func capsuleSurface(tint: Color? = nil) -> some View {
        if #available(macOS 26.0, *) {
            let glass: Glass = tint.map { Glass.regular.tint($0) } ?? .regular
            self.glassEffect(glass, in: Capsule())
        } else {
            self
                .background((tint ?? Color.primary).opacity(0.12), in: Capsule())
                .overlay(Capsule().strokeBorder(Color.primary.opacity(0.08), lineWidth: 1))
        }
    }

    /// Native Liquid Glass prominent button style on macOS 26/27.
    @ViewBuilder
    func prominentGlassButton() -> some View {
        if #available(macOS 26.0, *) {
            self.buttonStyle(.glassProminent)
        } else {
            self.buttonStyle(.borderedProminent)
        }
    }

    /// Native Liquid Glass standard button style on macOS 26/27.
    @ViewBuilder
    func glassButton() -> some View {
        if #available(macOS 26.0, *) {
            self.buttonStyle(.glass)
        } else {
            self.buttonStyle(.bordered)
        }
    }

    @ViewBuilder
    func pageBackground() -> some View {
        self.background(Color(nsColor: .windowBackgroundColor).ignoresSafeArea())
    }
}
