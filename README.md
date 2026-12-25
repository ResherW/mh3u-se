# MH3U Save Editor（简体中文汉化版）

[![CI](https://github.com/ResherW/mh3u-se/actions/workflows/ci.yml/badge.svg)](https://github.com/ResherW/mh3u-se/actions/workflows/ci.yml)
[![License: GPL-3.0-or-later](https://img.shields.io/badge/License-GPL--3.0--or--later-blue.svg)](LICENSE)
[![Version](https://img.shields.io/badge/version-1.5.1-blue.svg)](CHANGELOG.md)

基于 [gocario/mh3u-se](https://github.com/gocario/mh3u-se) 移植并汉化的《怪物猎人3G HD / Monster Hunter 3 Ultimate》（3DS / Wii U）存档查看与编辑工具。

当前版本 **v1.5.1**：在保留原版 C++ 存档读写逻辑与数据结构的基础上，完成 **简体中文界面与全量数据汉化**，同时提供两套原生界面：

- **macOS 版**：SwiftUI 原生开发，适配 **Intel（x86_64）与 Apple Silicon（arm64）Universal**，采用 **macOS 27 原生样式（Liquid Glass）**，旧版 macOS 自动回退为系统材质。
- **Windows 版**：Qt 6 + **Windows 11 Fluent Design（WinUI 3）**，提供 **x64 与 ARM64** 安装包与便携版。

## 开发者信息

| 角色 | 开发者 | 仓库 / 链接 |
| --- | --- | --- |
| 原始开发者 / Original Author | **gocario** | [https://github.com/gocario/mh3u-se](https://github.com/gocario/mh3u-se) |
| 简体中文汉化 / macOS SwiftUI 与 Windows 11 UI / 跨平台打包维护 | **Resher** | [Gitea](https://gitea.resher.top/Resher/mh3u-se) · [GitHub](https://github.com/ResherW/mh3u-se) |

- 开源许可证：**GNU General Public License v3.0 or later (GPL-3.0-or-later)**，详见 [LICENSE](LICENSE) 与 [NOTICE](NOTICE)。
- 完整作者信息见 [AUTHORS.md](AUTHORS.md)，版本变更记录见 [CHANGELOG.md](CHANGELOG.md)，参与贡献见 [CONTRIBUTING.md](CONTRIBUTING.md)。
- 程序内「关于」页面 / 对话框、macOS `Info.plist`、Windows `VERSIONINFO` 与 `--version` 输出均包含上述开发者与版权信息。

## 发行渠道（两个版本）

仓库同时托管在 **本地 Gitea** 与 **GitHub**，功能完全一致，仅发行标识与关于页面的主仓库链接不同：

| 版本 | 仓库 | 发行包命名 |
| --- | --- | --- |
| Gitea 版 | [gitea.resher.top/Resher/mh3u-se](https://gitea.resher.top/Resher/mh3u-se) | `...-macOS-universal-Gitea.dmg` / `.zip` |
| GitHub 版 | [github.com/ResherW/mh3u-se](https://github.com/ResherW/mh3u-se) | `...-macOS-universal-GitHub.dmg` / `.zip` |

## 功能特性

- **角色信息**：性别、脸型、发型、名字、金钱、声线、莫加点数
- **背包与收纳**：剑士背包（3 页 × 8 格）、枪手背包（4 页 × 8 格）、物品箱（10 页 × 100 格）、装备箱（10 页 × 100 格）
- **装备编辑**：
  - 武器（大剑、片手剑、大锤、长枪、重弩、轻弩、太刀、斩击斧、铳枪、弓、双刀、狩猎笛）
  - 防具（头、胸、臂、腰、腿）
  - 护石（护石类型、孔数、2 个技能及技能值、3 个装饰珠）
  - 通用装备 16 字节原始数据编辑（高级）
- **多语言数据支持**：内置 `简体中文`（默认）、`English`、`Français`，可在「选项」中即时切换数据语言
- **存档安全**：所有编辑页与弹出面板均支持「保存 / 取消（或还原）」，取消不会写入数据；保存前请自行备份原始存档

### macOS 27 原生界面（SwiftUI）

- `NavigationSplitView` 侧边导航 + 概览仪表盘卡片；`NavigationTitle` 与系统工具栏按钮融入统一标题栏
- **Liquid Glass**：卡片、状态徽章、底部提示与按钮使用 macOS 26/27 原生 `.glassEffect`、`.glass` / `.glassProminent` 按钮样式（macOS 15–25 自动回退为 `regularMaterial`）
- 编辑面板采用 macOS 原生 `Form(.formStyle(.grouped))` 分组表单 + Sheet，取消关闭即自动回滚草稿
- 背包 / 物品箱 / 装备箱采用自适应格子布局，支持悬停高亮与道具 / 装备名称提示
- 系统字体（SF Pro / 苹方）、SF Symbols、浅色 / 深色自动跟随系统
- Universal 2 通用二进制：Apple Silicon 与 Intel 原生运行（x86_64 已通过 Rosetta 验证）

### Windows 11 原生界面（Qt 6 / Fluent Design）

- NavigationView 风格侧边导航 + 概览仪表盘卡片布局
- 全部编辑对话框统一为 ContentDialog 风格：卡片分组、圆角控件、主按钮强调色、右下角「取消 / 保存」
- Segoe UI Variable / Microsoft YaHei UI 字体，Fluent 浅色 / 深色配色自动跟随 Windows 11 系统主题
- 原生 DWM 圆角窗口、沉浸式深色标题栏、标题栏 / 边框颜色与界面表面一致

## 下载与安装

发布页（Gitea Releases / GitHub Releases）提供以下文件及 `SHA256SUMS.txt`。每个 Release 附带对应渠道的 macOS 安装包（Gitea Release → Gitea 版，GitHub Release → GitHub 版）以及全部 Windows 安装包；两个 macOS 版本功能完全一致，仅发行标识与「关于」页面的主仓库链接不同。

### macOS（Universal：Apple Silicon + Intel）

| 文件 | 说明 |
| --- | --- |
| `MH3U-Save-Editor-zh-CN-macOS-universal-Gitea.dmg` | Gitea 版磁盘映像（随 Gitea Release 发布） |
| `MH3U-Save-Editor-zh-CN-macOS-universal-Gitea.zip` | Gitea 版便携压缩包 |
| `MH3U-Save-Editor-zh-CN-macOS-universal-GitHub.dmg` | GitHub 版磁盘映像（随 GitHub Release 发布） |
| `MH3U-Save-Editor-zh-CN-macOS-universal-GitHub.zip` | GitHub 版便携压缩包 |

- 系统要求：macOS 15.0 或更高；macOS 26/27 上启用原生 Liquid Glass 样式。
- 应用使用 ad-hoc 签名、未经过 Apple Developer ID 公证。首次从网络下载打开时，请右键点击 App →「打开」，或执行：
  ```bash
  xattr -dr com.apple.quarantine "/Applications/MH3U Save Editor.app"
  ```
- 校验下载：`shasum -a 256 <文件>`，与 `SHA256SUMS.txt` 对比。

### Windows x64（Intel / AMD 64 位）

| 文件 | 说明 |
| --- | --- |
| `MH3U-Save-Editor-zh-CN-Setup.exe` | Windows 64 位中文安装包（NSIS，创建桌面 / 开始菜单快捷方式与卸载程序） |
| `MH3U-Save-Editor-zh-CN-win64-portable.zip` | Windows 64 位绿色便携版 |

### Windows ARM64（Windows 11 on ARM，如骁龙 X 系列 / Apple Silicon 虚拟机）

| 文件 | 说明 |
| --- | --- |
| `MH3U-Save-Editor-zh-CN-arm64-Setup.exe` | Windows ARM64 中文安装包（独立安装目录与卸载项，可与 x64 版共存） |
| `MH3U-Save-Editor-zh-CN-winarm64-portable.zip` | Windows ARM64 绿色便携版 |

- 便携版解压到任意目录，双击 `MH3U Save Editor GUI.exe` 即可运行。
- 安装版默认安装到 `Program Files\MH3U Save Editor`（ARM64 版为 `Program Files\MH3U Save Editor ARM64`）。
- 支持 Windows 10（1809 及以上）与 Windows 11；在 Windows 10 上自动回退为兼容样式（`windowsvista` / Fluent 配色），在 Windows 11 上启用原生 `windows11` 样式与 DWM 圆角 / 标题栏配色。
- 请保持 `platforms/`、`styles/`、`*.dll` 与 `data/` 目录与可执行文件位于同一目录。
- 校验下载（PowerShell）：`certutil -hashfile <文件> SHA256`。

### 日志与故障排查（Windows）

- 运行日志：`%LOCALAPPDATA%\MH3U Save Editor\logs\mh3u-se.log`（若该目录不可写，则回退到程序目录下的 `logs\mh3u-se.log`）。
- 日志记录程序启动版本 / 系统 / Qt 信息、数据加载、存档读取与保存、语言切换；发生原生崩溃（访问冲突、堆损坏等）时会追加 `FATAL` 段，包含异常代码、崩溃地址所在模块及偏移、调用栈模块偏移，便于定位问题。
- v1.5.0 及更早版本没有内置日志文件。若使用旧版本崩溃，可在 Windows「事件查看器」（`eventvwr.msc`）→「Windows 日志」→「应用程序」中查看来源为 `Application Error` / `Windows Error Reporting`（事件 ID 1000 / 1001）的记录；WER 报告可能位于 `C:\ProgramData\Microsoft\Windows\WER\ReportArchive`，转储文件可能位于 `%LOCALAPPDATA%\CrashDumps`。

### 存档使用提示

1. 启动后点击「读取存档」（⌘O / Ctrl+O），选择 3DS / Wii U 存档中的 `user1`、`user2` 或 `user3` 文件（大小应为 35328 字节）。
2. 在侧边栏打开角色信息、剑士 / 枪手背包、物品箱或装备箱；点击格子或表单进行编辑。
3. 修改完成后点击「保存存档」（⌘S / Ctrl+S）写回文件；macOS 可使用「另存为…」（⇧⌘S）保留副本。建议修改前备份原始存档。

### 命令行参数

- macOS：`--version`（版本、架构、开发者、许可证）、`--help`、`--selftest <savefile>`（非 GUI 往返自检）
- Windows：`--version`、`--check`（自检中文数据文件加载，返回码 0 表示正常）

## 目录结构

```text
Package.swift                    # macOS SwiftUI 应用 Swift Package（复用 C++ 核心）
app/
  MH3U Save Editor/              # 原版核心存档解析与数据读取（C++17，跨平台共用）
  MH3U Save Editor GUI/          # Qt 6 GUI 前端（简体中文 / Windows 11 Fluent UI）
  macos/                         # macOS 27 原生 SwiftUI 前端
    Sources/
      MH3UCoreBridge/            # ObjC++ 桥接层（加载数据表、读写存档快照）
      MH3UApp/                   # SwiftUI 视图、模型、主题与 CLI
    Resources/Info.plist.in      # Info.plist 模板（按 Gitea / GitHub 渠道生成）
data/
  en/                            # 英文原始数据（26 个文件）
  fr/                            # 法文原始数据（26 个文件）
  zh/                            # 简体中文汉化数据（26 个文件，行号与 en 严格一致）
packaging/
  app.qrc                        # Qt 嵌入的应用图标与控件图标资源
  windows.rc                     # Windows VERSIONINFO 与图标资源
  installer.nsi                  # NSIS 简体中文安装包脚本（支持 x64 / ARM64）
  icons/                         # 应用 .ico、.icns 与界面图标资源
scripts/
  build-macos.sh                 # 构建 macOS Universal Gitea / GitHub 双版本 DMG + ZIP
  build-windows.sh               # macOS 交叉编译 Windows x64 / ARM64 便携版与安装包
tests/
  test_core.cpp                  # 核心数据读取与存档往返测试
.github/                         # CI 工作流、Issue / PR 模板
AUTHORS.md / NOTICE / CHANGELOG.md / CONTRIBUTING.md / SECURITY.md / CODE_OF_CONDUCT.md / LICENSE
```

## 构建方法

### macOS（SwiftUI Universal）

需要 Xcode 27 / Swift 6.4（macOS 15+ SDK，建议在 macOS 27 上构建）：

```bash
# 同时生成 Gitea 版与 GitHub 版的 DMG 和 ZIP
./scripts/build-macos.sh all

# 仅构建指定发行版本
./scripts/build-macos.sh gitea
./scripts/build-macos.sh github
```

产物输出到 `dist/`，脚本会自动完成 `lipo` 合并（arm64 + x86_64）、ad-hoc 签名与 `codesign --verify` 校验。

### Windows（交叉编译 Qt 6）

需要准备：

- **x64**：MinGW-w64 GCC 13.1.0（posix-seh，MSVCRT）工具链，需与 Qt 6.9.3 官方 MinGW x64 运行时 DLL 匹配（默认 `/tmp/mingw1310/Tools/mingw1310_64`；在 macOS/Linux 上通过 Wine / CrossOver 运行该 Windows 工具链）与 Qt 6.9.3 MinGW x86_64 SDK（`qtbase` + 匹配的 MinGW 运行时 DLL）。**不要使用 UCRT 工具链（如 Homebrew GCC 16）**，脚本会检查可执行文件不得导入 `api-ms-win-crt-*`
- **ARM64**：`llvm-mingw` 的 `aarch64-w64-mingw32-clang++` 与为 `aarch64-w64-mingw32` 构建的 Qt 6.9.3 qtbase（Core、Gui、Widgets）
- **通用**：与目标 Qt 版本匹配的宿主机 `moc` / `rcc`（默认查找 `/tmp/qt693-mac/libexec/moc`，回退到 Homebrew Qt）、`zip` 与 `makensis`

```bash
./scripts/build-windows.sh all     # 同时构建 x64 与 ARM64
./scripts/build-windows.sh x64
./scripts/build-windows.sh arm64
```

可用环境变量覆盖路径：`MINGW13_DIR`、`WINE`、`WINEPREFIX`、`QT_WIN_DIR`、`CXX`、`WINDRES`、`MOC`、`RCC`、`LLVM_MINGW_ROOT`。

### 原生 Qt 构建（Windows / macOS / Linux）

安装 Qt 6（Core、Gui、Widgets）并使用 CMake：

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## 致谢与许可

- 原项目：[gocario/mh3u-se](https://github.com/gocario/mh3u-se)（原始开发者：**gocario**）
- 简体中文汉化、macOS 27 SwiftUI 界面、Windows 11 Fluent UI 与跨平台打包维护：**Resher**（[Gitea](https://gitea.resher.top/Resher/mh3u-se) · [GitHub](https://github.com/ResherW/mh3u-se)）
- 本项目以 GPL-3.0-or-later 许可发布，详见 [LICENSE](LICENSE) 与 [NOTICE](NOTICE)
- 本软件为第三方存档编辑工具，与 CAPCOM / Nintendo 无任何关联；《怪物猎人》相关商标与版权归其各自权利人所有
