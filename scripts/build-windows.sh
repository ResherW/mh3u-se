#!/usr/bin/env bash
set -euo pipefail

# Cross-compile MH3U Save Editor (Simplified Chinese) for 64-bit Windows from macOS/Linux.
# Requirements:
#   - x86_64-w64-mingw32-g++ (Homebrew mingw-w64 on macOS)
#   - Qt 6.9.3 MinGW x86_64 SDK (qtbase + matching MinGW runtime DLLs)
#   - host moc compatible with the target Qt headers (Qt 6.9/6.12 revision 69)
#
# Example:
#   QT_WIN_DIR=/path/to/6.9.3/mingw_64 ./scripts/build-windows.sh

ROOT_DIR="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT_DIR"

QT_WIN_DIR="${QT_WIN_DIR:-/tmp/qt693}"
CXX="${CXX:-x86_64-w64-mingw32-g++}"
MOC="${MOC:-/opt/homebrew/share/qt/libexec/moc}"

if [[ ! -d "$QT_WIN_DIR/include/QtWidgets" ]]; then
    echo "ERROR: QT_WIN_DIR does not look like a Qt Windows SDK: $QT_WIN_DIR" >&2
    exit 1
fi

CORE_DIR="app/MH3U Save Editor/MH3U Save Editor"
GUI_DIR="app/MH3U Save Editor GUI/MH3U Save Editor GUI"
BUILD_DIR="$ROOT_DIR/build-win"
DIST_ROOT="$ROOT_DIR/dist"
PKG_NAME="MH3U-Save-Editor-zh-CN-win64"
PKG_DIR="$DIST_ROOT/$PKG_NAME"

rm -rf "$BUILD_DIR"
mkdir -p "$BUILD_DIR/moc" "$BUILD_DIR/obj"

MOC_FLAGS=(
    "-I$CORE_DIR"
    "-I$GUI_DIR"
    "-I$GUI_DIR/widget"
)

GUI_HEADERS=(
    "$GUI_DIR/mh3u_sv.hpp"
    "$GUI_DIR/widget/qarmor.hpp"
    "$GUI_DIR/widget/qbox.hpp"
    "$GUI_DIR/widget/qcharacter.hpp"
    "$GUI_DIR/widget/qcharm.hpp"
    "$GUI_DIR/widget/qchest.hpp"
    "$GUI_DIR/widget/qequipment.hpp"
    "$GUI_DIR/widget/qinventory.hpp"
    "$GUI_DIR/widget/qitem.hpp"
    "$GUI_DIR/widget/qoption.hpp"
    "$GUI_DIR/widget/qpouch.hpp"
    "$GUI_DIR/widget/qweapon.hpp"
)

for header in "${GUI_HEADERS[@]}"; do
    base="$(basename "$header" .hpp)"
    "$MOC" "${MOC_FLAGS[@]}" "$header" -o "$BUILD_DIR/moc/moc_${base}.cpp"
done

CXXFLAGS=(
    -O2
    -std=gnu++17
    -DQT_NO_DEBUG
    -DQT_CORE_LIB
    -DQT_GUI_LIB
    -DQT_WIDGETS_LIB
    -Wno-sfinae-incomplete
    -Wno-deprecated-declarations
    "-I$QT_WIN_DIR/include"
    "-I$QT_WIN_DIR/include/QtCore"
    "-I$QT_WIN_DIR/include/QtGui"
    "-I$QT_WIN_DIR/include/QtWidgets"
    "-I$GUI_DIR"
    "-I$GUI_DIR/widget"
    "-I$CORE_DIR"
)

SOURCES=(
    "$CORE_DIR/mh3u_ds.cpp"
    "$CORE_DIR/mh3u_se.cpp"
    "$GUI_DIR/main.cpp"
    "$GUI_DIR/mh3u_sv.cpp"
    "$GUI_DIR/widget/qarmor.cpp"
    "$GUI_DIR/widget/qbox.cpp"
    "$GUI_DIR/widget/qcharacter.cpp"
    "$GUI_DIR/widget/qcharm.cpp"
    "$GUI_DIR/widget/qchest.cpp"
    "$GUI_DIR/widget/qequipment.cpp"
    "$GUI_DIR/widget/qinventory.cpp"
    "$GUI_DIR/widget/qitem.cpp"
    "$GUI_DIR/widget/qoption.cpp"
    "$GUI_DIR/widget/qpouch.cpp"
    "$GUI_DIR/widget/qweapon.cpp"
)
for moc_src in "$BUILD_DIR"/moc/moc_*.cpp; do
    SOURCES+=("$moc_src")
done

OBJECTS=()
for src in "${SOURCES[@]}"; do
    obj="$BUILD_DIR/obj/$(basename "$src" .cpp).o"
    echo "Compiling: $src"
    "$CXX" "${CXXFLAGS[@]}" -c "$src" -o "$obj"
    OBJECTS+=("$obj")
done

EXE_PATH="$BUILD_DIR/MH3U Save Editor GUI.exe"
echo "Linking: $EXE_PATH"
"$CXX" -O2 -mwindows -static-libgcc -static-libstdc++ \
    "${OBJECTS[@]}" \
    -Wl,--start-group \
    "-L$QT_WIN_DIR/lib" \
    -lQt6EntryPoint -lQt6Widgets -lQt6Gui -lQt6Core \
    -Wl,--end-group \
    -o "$EXE_PATH"

echo "Assembling portable package: $PKG_DIR"
rm -rf "$PKG_DIR"
mkdir -p "$PKG_DIR/platforms" "$PKG_DIR/styles" "$PKG_DIR/data"

cp "$EXE_PATH" "$PKG_DIR/"
cp "$QT_WIN_DIR/bin/Qt6Core.dll" "$PKG_DIR/"
cp "$QT_WIN_DIR/bin/Qt6Gui.dll" "$PKG_DIR/"
cp "$QT_WIN_DIR/bin/Qt6Widgets.dll" "$PKG_DIR/"
cp "$QT_WIN_DIR/plugins/platforms/qwindows.dll" "$PKG_DIR/platforms/"
if [[ -d "$QT_WIN_DIR/plugins/styles" ]]; then
    cp "$QT_WIN_DIR/plugins/styles/"*.dll "$PKG_DIR/styles/" 2>/dev/null || true
fi

for runtime in libgcc_s_seh-1.dll libstdc++-6.dll libwinpthread-1.dll; do
    if [[ -f "$QT_WIN_DIR/bin/$runtime" ]]; then
        cp "$QT_WIN_DIR/bin/$runtime" "$PKG_DIR/"
    else
        rt_path="$("$CXX" -print-file-name="$runtime")"
        if [[ -f "$rt_path" ]]; then
            cp "$rt_path" "$PKG_DIR/"
        else
            echo "WARNING: runtime DLL not found: $runtime" >&2
        fi
    fi
done

cp -R data/en data/zh data/fr "$PKG_DIR/data/"
cp README.md "$PKG_DIR/"

ZIP_PATH="$DIST_ROOT/${PKG_NAME}-portable.zip"
rm -f "$ZIP_PATH"
(cd "$DIST_ROOT" && zip -r -q "$(basename "$ZIP_PATH")" "$PKG_NAME")

if command -v makensis >/dev/null 2>&1; then
    echo "Building NSIS installer..."
    makensis -DVERSION="1.3.0" \
        "-DPKG_DIR=$PKG_DIR" \
        "-DOUTFILE=$DIST_ROOT/MH3U-Save-Editor-zh-CN-Setup.exe" \
        packaging/installer.nsi
fi

echo "Done:"
ls -lh "$EXE_PATH" "$ZIP_PATH" "$DIST_ROOT/MH3U-Save-Editor-zh-CN-Setup.exe" 2>/dev/null || true
