#!/usr/bin/env bash
set -euo pipefail

# Cross-compile MH3U Save Editor (Simplified Chinese, Windows 11 Fluent UI) for Windows.
#
# Usage:
#   ./scripts/build-windows.sh [x64|arm64|all]
#
# Requirements (x64):
#   - MinGW-w64 GCC 13.1.0 (posix-seh, MSVCRT) matching the official Qt 6.9.3
#     MinGW x86_64 runtime DLLs, e.g. /tmp/mingw1310/Tools/mingw1310_64
#     (Windows-hosted toolchain; on macOS/Linux it runs through Wine/CrossOver)
#   - Qt 6.9.3 MinGW x86_64 SDK (qtbase + matching MinGW runtime DLLs)
# Requirements (arm64):
#   - llvm-mingw (aarch64-w64-mingw32-clang++), e.g. /tmp/llvm-mingw
#   - Qt 6.9.3 built for aarch64-w64-mingw32 (qtbase), e.g. /tmp/qt693-arm64
# Common:
#   - matching Qt 6.9.3 host tools (moc / rcc) or compatible host Qt
#   - zip and makensis (for portable zip and NSIS installer)
#
# Environment overrides:
#   MINGW13_DIR, WINE, WINEPREFIX, QT_WIN_DIR, CXX, WINDRES, MOC, RCC, LLVM_MINGW_ROOT

ROOT_DIR="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT_DIR"

ARCH="${1:-${TARGET_ARCH:-x64}}"
if [[ "$ARCH" == "all" ]]; then
    "$0" x64
    "$0" arm64
    exit 0
fi

VERSION="1.5.1"

MOC="${MOC:-/tmp/qt693-mac/libexec/moc}"
if [[ ! -x "$MOC" ]]; then
    MOC="${MOC:-/opt/homebrew/share/qt/libexec/moc}"
fi
RCC="${RCC:-/tmp/qt693-mac/libexec/rcc}"
if [[ ! -x "$RCC" ]]; then
    RCC="${RCC:-/opt/homebrew/share/qt/libexec/rcc}"
fi

if [[ "$ARCH" == "x64" ]]; then
    # Qt 6.9.3 official MinGW x64 binaries are built with MinGW-Builds GCC 13.1.0
    # (posix-seh, MSVCRT). The compiler must use the same CRT (msvcrt.dll);
    # mixing in a UCRT toolchain (e.g. Homebrew GCC 16) creates two heaps in one
    # process and causes heap corruption / crashes when Qt dialogs open.
    MINGW13_DIR="${MINGW13_DIR:-/tmp/mingw1310/Tools/mingw1310_64}"
    if [[ -d "$MINGW13_DIR" ]]; then
        MINGW13_DIR="$(cd "$MINGW13_DIR" && pwd)"
    fi
    CXX="${CXX:-$MINGW13_DIR/bin/x86_64-w64-mingw32-g++.exe}"
    WINDRES="${WINDRES:-$MINGW13_DIR/bin/windres.exe}"
    QT_WIN_DIR="${QT_WIN_DIR:-/tmp/qt693}"
    BUILD_DIR="$ROOT_DIR/build-win64"
    PKG_NAME="MH3U-Save-Editor-zh-CN-win64"
    ZIP_NAME="MH3U-Save-Editor-zh-CN-win64-portable.zip"
    SETUP_NAME="MH3U-Save-Editor-zh-CN-Setup.exe"
    ARCH_LABEL="x64"
    EXTRA_RUNTIME_DLLS=(libgcc_s_seh-1.dll libstdc++-6.dll libwinpthread-1.dll)
    LINK_EXTRA=(-mwindows)
    RUNTIME_SEARCH_DIRS=("$MINGW13_DIR/bin" "$MINGW13_DIR/x86_64-w64-mingw32/lib" "$QT_WIN_DIR/bin")

    WINE_TOOLCHAIN=0
    if [[ "$CXX" == *.exe ]]; then
        WINE_TOOLCHAIN=1
        if [[ -z "${WINE:-}" ]]; then
            for candidate in \
                "/Applications/CrossOver Preview.app/Contents/SharedSupport/CrossOver/lib/wine/x86_64-unix/wine" \
                "$(command -v wine64 2>/dev/null || true)" \
                "$(command -v wine 2>/dev/null || true)"; do
                if [[ -n "$candidate" && -x "$candidate" ]]; then
                    WINE="$candidate"
                    break
                fi
            done
        fi
        if [[ -z "${WINE:-}" || ! -x "$WINE" ]]; then
            echo "ERROR: x64 compiler is a Windows .exe toolchain ($CXX), but no Wine/CrossOver runner was found." >&2
            echo "       Set WINE=/path/to/wine (or use a native MSVCRT MinGW-w64 GCC 13 toolchain via CXX)." >&2
            exit 1
        fi
        WINEPREFIX="${WINEPREFIX:-${TMPDIR:-$HOME/.cache}/mh3u-se-wineprefix}"
        export WINEPREFIX
        export WINEDEBUG="${WINEDEBUG:--all}"
        export WINEPATH="Z:$(printf '%s' "$MINGW13_DIR/bin" | tr '/' '\\');Z:$(printf '%s' "$MINGW13_DIR/x86_64-w64-mingw32/bin" | tr '/' '\\')"
    fi
elif [[ "$ARCH" == "arm64" ]]; then
    LLVM_MINGW_ROOT="${LLVM_MINGW_ROOT:-/tmp/llvm-mingw}"
    CXX="${CXX:-$LLVM_MINGW_ROOT/bin/aarch64-w64-mingw32-clang++}"
    WINDRES="${WINDRES:-$LLVM_MINGW_ROOT/bin/aarch64-w64-mingw32-windres}"
    QT_WIN_DIR="${QT_WIN_DIR:-/tmp/qt693-arm64}"
    BUILD_DIR="$ROOT_DIR/build-winarm64"
    PKG_NAME="MH3U-Save-Editor-zh-CN-winarm64"
    ZIP_NAME="MH3U-Save-Editor-zh-CN-winarm64-portable.zip"
    SETUP_NAME="MH3U-Save-Editor-zh-CN-arm64-Setup.exe"
    ARCH_LABEL="ARM64"
    EXTRA_RUNTIME_DLLS=(libc++.dll libunwind.dll libwinpthread-1.dll)
    LINK_EXTRA=(-mwindows)
    RUNTIME_SEARCH_DIRS=("$LLVM_MINGW_ROOT/aarch64-w64-mingw32/bin" "$QT_WIN_DIR/bin")
else
    echo "Usage: $0 [x64|arm64|all]" >&2
    exit 1
fi

if [[ ! -d "$QT_WIN_DIR/include/QtWidgets" ]]; then
    echo "ERROR: QT_WIN_DIR does not look like a Qt Windows SDK: $QT_WIN_DIR" >&2
    exit 1
fi
if [[ ! -x "$MOC" ]]; then
    echo "ERROR: moc not found: $MOC" >&2
    exit 1
fi
if [[ ! -x "$RCC" ]]; then
    echo "ERROR: rcc not found: $RCC" >&2
    exit 1
fi
if [[ ! -x "$CXX" ]] && ! command -v "$CXX" >/dev/null 2>&1; then
    echo "ERROR: C++ compiler not found: $CXX" >&2
    exit 1
fi
if [[ ! -x "$WINDRES" ]] && ! command -v "$WINDRES" >/dev/null 2>&1; then
    echo "ERROR: windres not found: $WINDRES" >&2
    exit 1
fi

run_tool() {
    if [[ "$1" == *.exe ]]; then
        "$WINE" "$@"
    else
        "$@"
    fi
}

CORE_DIR="app/MH3U Save Editor/MH3U Save Editor"
GUI_DIR="app/MH3U Save Editor GUI/MH3U Save Editor GUI"
DIST_ROOT="$ROOT_DIR/dist"
PKG_DIR="$DIST_ROOT/$PKG_NAME"

echo "=== Building MH3U Save Editor v$VERSION ($ARCH_LABEL) ==="
rm -rf "$BUILD_DIR"
mkdir -p "$BUILD_DIR/moc" "$BUILD_DIR/obj"

MOC_FLAGS=(
    "-I$CORE_DIR"
    "-I$GUI_DIR"
    "-I$GUI_DIR/widget"
)

GUI_HEADERS=(
    "$GUI_DIR/aboutdialog.hpp"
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

echo "Compiling Qt resources..."
"$RCC" packaging/app.qrc -o "$BUILD_DIR/qrc_app.cpp"

echo "Compiling Windows version resource and app icon..."
run_tool "$WINDRES" -I packaging packaging/windows.rc -o "$BUILD_DIR/app_res.o"

CXXFLAGS=(
    -O2
    -std=gnu++17
    -DQT_NO_DEBUG
    -DQT_CORE_LIB
    -DQT_GUI_LIB
    -DQT_WIDGETS_LIB
    -DUNICODE
    -D_UNICODE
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
    "$GUI_DIR/applog.cpp"
    "$GUI_DIR/mh3u_sv.cpp"
    "$GUI_DIR/win11theme.cpp"
    "$GUI_DIR/aboutdialog.cpp"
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
    "$BUILD_DIR/qrc_app.cpp"
)
for moc_src in "$BUILD_DIR"/moc/moc_*.cpp; do
    SOURCES+=("$moc_src")
done

OBJECTS=()
for src in "${SOURCES[@]}"; do
    obj="$BUILD_DIR/obj/$(basename "$src" .cpp).o"
    echo "Compiling: $src"
    run_tool "$CXX" "${CXXFLAGS[@]}" -c "$src" -o "$obj"
    OBJECTS+=("$obj")
done

EXE_PATH="$BUILD_DIR/MH3U Save Editor GUI.exe"
echo "Linking: $EXE_PATH"
run_tool "$CXX" -O2 "${LINK_EXTRA[@]}" \
    "${OBJECTS[@]}" "$BUILD_DIR/app_res.o" \
    -Wl,--start-group \
    "-L$QT_WIN_DIR/lib" \
    -lQt6EntryPoint -lQt6Widgets -lQt6Gui -lQt6Core \
    -Wl,--end-group \
    -ldwmapi -lshell32 \
    -o "$EXE_PATH"

if [[ "$ARCH" == "x64" ]]; then
    OBJDUMP="${OBJDUMP:-}"
    if [[ -z "$OBJDUMP" ]]; then
        if [[ -x "$MINGW13_DIR/bin/objdump.exe" ]]; then
            OBJDUMP="$MINGW13_DIR/bin/objdump.exe"
        else
            OBJDUMP="$(command -v x86_64-w64-mingw32-objdump 2>/dev/null || true)"
        fi
    fi
    if [[ -n "$OBJDUMP" ]]; then
        IMPORTS="$(run_tool "$OBJDUMP" -p "$EXE_PATH" 2>/dev/null || true)"
        if grep -q 'DLL Name: api-ms-win-crt-' <<<"$IMPORTS"; then
            echo "ERROR: x64 executable imports UCRT (api-ms-win-crt-*), which mismatches the bundled MSVCRT Qt DLLs." >&2
            echo "       Use the MinGW-w64 GCC 13.1.0 posix-seh MSVCRT toolchain (see script header)." >&2
            exit 1
        fi
        if ! grep -qi 'DLL Name: msvcrt\.dll' <<<"$IMPORTS"; then
            echo "ERROR: x64 executable does not import msvcrt.dll (unexpected CRT configuration)." >&2
            exit 1
        fi
    fi
fi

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

find_runtime() {
    local name="$1"
    local d
    for d in "${RUNTIME_SEARCH_DIRS[@]}"; do
        if [[ -f "$d/$name" ]]; then
            echo "$d/$name"
            return 0
        fi
    done
    if [[ "$ARCH" == "x64" ]]; then
        local rt_path
        rt_path="$(run_tool "$CXX" -print-file-name="$name" 2>/dev/null | tr -d '\r' || true)"
        if [[ "$rt_path" == Z:* ]]; then
            rt_path="/$(printf '%s' "${rt_path#Z:}" | tr '\\' '/')"
        fi
        if [[ -f "$rt_path" ]]; then
            echo "$rt_path"
            return 0
        fi
    fi
    return 1
}

for runtime in "${EXTRA_RUNTIME_DLLS[@]}"; do
    if rt_path="$(find_runtime "$runtime")"; then
        cp "$rt_path" "$PKG_DIR/"
    else
        echo "WARNING: runtime DLL not found: $runtime" >&2
    fi
done

cp -R data/en data/zh data/fr "$PKG_DIR/data/"
cp README.md LICENSE NOTICE AUTHORS.md CHANGELOG.md "$PKG_DIR/"
cp packaging/icons/app.ico "$PKG_DIR/MH3U-Save-Editor.ico"

ZIP_PATH="$DIST_ROOT/$ZIP_NAME"
echo "Creating portable archive: $ZIP_PATH"
rm -f "$ZIP_PATH"
(cd "$DIST_ROOT" && zip -r -q "$ZIP_NAME" "$PKG_NAME")

if command -v makensis >/dev/null 2>&1; then
    echo "Building NSIS installer: $DIST_ROOT/$SETUP_NAME"
    makensis -DVERSION="$VERSION" \
        -DARCH_LABEL="$ARCH_LABEL" \
        "-DPKG_DIR=$PKG_DIR" \
        "-DOUTFILE=$DIST_ROOT/$SETUP_NAME" \
        packaging/installer.nsi
else
    echo "WARNING: makensis not found, skipping installer" >&2
fi

echo "Done ($ARCH_LABEL):"
ls -lh "$EXE_PATH" "$ZIP_PATH" "$DIST_ROOT/$SETUP_NAME" 2>/dev/null || true
