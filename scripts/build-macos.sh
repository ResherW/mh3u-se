#!/usr/bin/env bash
# Build the native SwiftUI macOS app (Universal: arm64 + x86_64) and package
# two distribution editions:
#   - Gitea edition  (local Gitea repository / channel)
#   - GitHub edition (GitHub mirror repository / channel)
# Outputs DMG and ZIP packages into dist/.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

VERSION="1.5.0"
APP_NAME="MH3U Save Editor"
BUNDLE_NAME="$APP_NAME.app"
EXECUTABLE_NAME="MH3USaveEditor"
MIN_MACOS="15.0"
GITEA_URL="https://gitea.resher.top/Resher/mh3u-se"
GITHUB_URL="https://github.com/ResherW/mh3u-se"

TARGET="${1:-all}"
case "$TARGET" in
    gitea|github|all) ;;
    *) echo "Usage: $0 [gitea|github|all]" >&2; exit 2 ;;
esac

echo "==> Building SwiftUI app (release, arm64 + x86_64)"
rm -rf "build-macos-arm64" "build-macos-x86_64"
swift build -c release --triple "arm64-apple-macosx${MIN_MACOS}" --scratch-path "build-macos-arm64"
swift build -c release --triple "x86_64-apple-macosx${MIN_MACOS}" --scratch-path "build-macos-x86_64"

ARM64_BIN_DIR="$(swift build -c release --triple "arm64-apple-macosx${MIN_MACOS}" --scratch-path "build-macos-arm64" --show-bin-path)"
X86_64_BIN_DIR="$(swift build -c release --triple "x86_64-apple-macosx${MIN_MACOS}" --scratch-path "build-macos-x86_64" --show-bin-path)"
ARM64_BIN="${ARM64_BIN_DIR}/${EXECUTABLE_NAME}"
X86_64_BIN="${X86_64_BIN_DIR}/${EXECUTABLE_NAME}"
for bin in "$ARM64_BIN" "$X86_64_BIN"; do
    if [ ! -f "$bin" ]; then
        echo "Build output not found: $bin" >&2
        exit 1
    fi
done

UNIVERSAL_BIN="build-macos-universal/${EXECUTABLE_NAME}"
mkdir -p "$(dirname "$UNIVERSAL_BIN")"
lipo -create "$ARM64_BIN" "$X86_64_BIN" -output "$UNIVERSAL_BIN"
lipo -info "$UNIVERSAL_BIN"

mkdir -p dist
WORK_DIR="dist/.macos-work"
rm -rf "$WORK_DIR"
mkdir -p "$WORK_DIR"

package_edition() {
    local channel="$1"
    local repo_url="$2"
    local edition_dir="$WORK_DIR/$channel"
    local app_dir="$edition_dir/${BUNDLE_NAME}"

    echo "==> Assembling ${channel} edition: $app_dir"
    mkdir -p "$app_dir/Contents/MacOS"
    mkdir -p "$app_dir/Contents/Resources"

    cp "$UNIVERSAL_BIN" "$app_dir/Contents/MacOS/${EXECUTABLE_NAME}"
    chmod +x "$app_dir/Contents/MacOS/${EXECUTABLE_NAME}"

    # Game data tables (all three languages) and icon resources.
    ditto --norsrc --noextattr data "$app_dir/Contents/Resources/data"
    find "$app_dir/Contents/Resources/data" -name '.DS_Store' -delete
    cp packaging/icons/macos/AppIcon.icns "$app_dir/Contents/Resources/AppIcon.icns"
    cp packaging/icons/macos/app_1024.png "$app_dir/Contents/Resources/app_1024.png"

    # Legal / documentation files bundled with the app.
    for doc in LICENSE NOTICE AUTHORS.md CHANGELOG.md README.md; do
        if [ -f "$doc" ]; then
            cp "$doc" "$app_dir/Contents/Resources/$doc"
        fi
    done

    # Info.plist generated from template for this distribution channel.
    python3 - "$ROOT/app/macos/Resources/Info.plist.in" "$app_dir/Contents/Info.plist" "$channel" "$repo_url" <<'PY'
import sys
src, dst, channel, repo = sys.argv[1:5]
text = open(src, encoding="utf-8").read()
text = text.replace("__CHANNEL__", channel).replace("__REPO_URL__", repo)
open(dst, "w", encoding="utf-8").write(text)
PY
    printf 'APPL????' > "$app_dir/Contents/PkgInfo"
    plutil -lint "$app_dir/Contents/Info.plist"

    # Ad-hoc code signature (no Developer ID certificate required).
    xattr -cr "$app_dir"
    codesign --force --deep --sign - --timestamp=none "$app_dir"
    codesign --verify --deep --strict --verbose=2 "$app_dir"

    # ZIP portable package.
    local zip_stage="$WORK_DIR/zip-$channel"
    local zip_folder="$zip_stage/MH3U-Save-Editor-zh-CN-macOS-universal-$channel"
    mkdir -p "$zip_folder"
    ditto --norsrc --noextattr "$app_dir" "$zip_folder/${BUNDLE_NAME}"
    for doc in README.md LICENSE NOTICE AUTHORS.md CHANGELOG.md; do
        if [ -f "$doc" ]; then
            cp "$doc" "$zip_folder/$doc"
        fi
    done
    local zip_path="dist/MH3U-Save-Editor-zh-CN-macOS-universal-${channel}.zip"
    rm -f "$zip_path"
    ditto -c -k --norsrc --noextattr --keepParent "$zip_folder" "$zip_path"

    # DMG disk image with Applications shortcut.
    local dmg_stage="$WORK_DIR/dmg-$channel"
    mkdir -p "$dmg_stage"
    ditto --norsrc --noextattr "$app_dir" "$dmg_stage/${BUNDLE_NAME}"
    ln -s /Applications "$dmg_stage/Applications"
    for doc in README.md LICENSE NOTICE; do
        if [ -f "$doc" ]; then
            cp "$doc" "$dmg_stage/$doc"
        fi
    done
    local dmg_path="dist/MH3U-Save-Editor-zh-CN-macOS-universal-${channel}.dmg"
    rm -f "$dmg_path"
    hdiutil create -quiet -volname "MH3U Save Editor ($channel)" \
        -srcfolder "$dmg_stage" -ov -format UDZO -fs HFS+ "$dmg_path"

    echo "    -> $zip_path"
    echo "    -> $dmg_path"
}

if [ "$TARGET" = "gitea" ] || [ "$TARGET" = "all" ]; then
    package_edition "Gitea" "$GITEA_URL"
fi
if [ "$TARGET" = "github" ] || [ "$TARGET" = "all" ]; then
    package_edition "GitHub" "$GITHUB_URL"
fi

echo "==> Verifying packages"
for f in dist/MH3U-Save-Editor-zh-CN-macOS-universal-*.zip dist/MH3U-Save-Editor-zh-CN-macOS-universal-*.dmg; do
    [ -f "$f" ] && ls -lh "$f"
done

echo "==> Done"
