# MH3U Save Editor（简体中文汉化版 · Windows 11 Fluent UI）

基于 [gocario/mh3u-se](https://github.com/gocario/mh3u-se) 移植并汉化的《怪物猎人3G HD / Monster Hunter 3 Ultimate》（3DS / Wii U）存档查看与编辑工具。

当前版本 **v1.4.0**：在保留原版存档读写逻辑与数据结构的基础上，完成了 **简体中文界面与全量数据汉化**、**Windows 11 原生设计规范（Fluent Design / WinUI 3）界面重构**、**Qt 6 兼容性修复**，并提供开箱即用的 **Windows x64 与 Windows ARM64** 安装包与便携版。

## 开发者信息

| 角色 | 开发者 | 仓库 / 链接 |
| --- | --- | --- |
| 原始开发者 / Original Author | **gocario** | [https://github.com/gocario/mh3u-se](https://github.com/gocario/mh3u-se) |
| 简体中文汉化 / Windows 11 UI / Windows 适配与打包 | **Resher** | [https://gitea.resher.top/Resher/mh3u-se](https://gitea.resher.top/Resher/mh3u-se) |

- 开源许可证：**GNU General Public License v3.0 or later (GPL-3.0-or-later)**，详见 [LICENSE](LICENSE) 与 [NOTICE](NOTICE)。
- 完整作者信息见 [AUTHORS.md](AUTHORS.md)，版本变更记录见 [CHANGELOG.md](CHANGELOG.md)。
- 程序内「关于」对话框与 Windows 可执行文件属性中同样包含上述开发者与版权信息。

## 功能特性

- **角色信息**：性别、脸型、发型、名字、金钱、声线、莫加点数
- **背包与收纳**：剑士背包（3 页）、枪手背包（4 页）、物品箱（10 页 × 100 格）、装备箱（10 页 × 100 格）
- **装备编辑**：
  - 武器（大剑、片手剑、大锤、长枪、重弩、轻弩、太刀、斩击斧、铳枪、弓、双刀、狩猎笛）
  - 防具（头、胸、臂、腰、腿）
  - 护石（护石类型、孔数、2 个技能及技能值、3 个装饰珠）
  - 通用装备原始字节编辑
- **多语言数据支持**：内置 `简体中文`（默认）、`English`、`Français`，可在「选项」中切换数据语言
- **Windows 11 原生界面**：
  - NavigationView 风格侧边导航 + 概览仪表盘卡片布局
  - 全部编辑对话框采用 Fluent ContentDialog 规范：卡片分组、圆角控件、主按钮强调色、统一间距与排版
  - Segoe UI Variable / Microsoft YaHei UI 字体，Fluent 浅色 / 深色配色自动跟随 Windows 11 系统主题
  - 原生 DWM 圆角窗口、沉浸式深色标题栏、标题栏 / 边框颜色与界面表面一致
  - 道具 / 装备格子悬停显示名称提示；对话框支持「保存 / 取消」并在取消时回滚修改

## Windows 下载与安装

发布页提供以下文件（均为独立运行包，无需安装 Qt 或任何运行库）：

### x64（Intel / AMD 64 位）

| 文件 | 说明 |
| --- | --- |
| `MH3U-Save-Editor-zh-CN-Setup.exe` | Windows 64 位中文安装包（NSIS，自动创建桌面 / 开始菜单快捷方式与卸载程序） |
| `MH3U-Save-Editor-zh-CN-win64-portable.zip` | Windows 64 位绿色便携版 |

### ARM64（Windows 11 on ARM，如高通骁龙 X 系列 / 苹果 Silicon 虚拟机）

| 文件 | 说明 |
| --- | --- |
| `MH3U-Save-Editor-zh-CN-arm64-Setup.exe` | Windows ARM64 中文安装包（NSIS，独立安装目录与卸载项，可与 x64 版共存） |
| `MH3U-Save-Editor-zh-CN-winarm64-portable.zip` | Windows ARM64 绿色便携版 |

- 便携版解压到任意目录，双击 `MH3U Save Editor GUI.exe` 即可运行。
- 安装版默认安装到 `Program Files\MH3U Save Editor`（ARM64 版为 `Program Files\MH3U Save Editor ARM64`）。
- 请保持 `platforms/`、`styles/`、`*.dll` 与 `data/` 目录与可执行文件在同一目录下。

### 存档使用提示

1. 启动后点击「读取存档」，选择 3DS / Wii U 存档中的 `user1`、`user2` 或 `user3` 文件（大小应为 35328 字节）。
2. 读取成功后可在左侧导航或概览页打开角色信息、背包、物品箱与装备箱。
3. 修改完成后点击「保存存档」；建议先备份原始存档后再覆盖写入。

### 命令行参数

- `--version`：输出程序版本、原始开发者、本地化维护者与许可证信息
- `--check`：自检中文数据文件加载（返回码 `0` 表示正常）

## 目录结构

```text
app/
  MH3U Save Editor/            # 原版核心存档解析与数据读取（C++）
  MH3U Save Editor GUI/        # Qt 6 GUI 前端（简体中文 / Windows 11 Fluent UI）
    version.hpp                # 应用版本、开发者与仓库信息
    win11theme.hpp/.cpp        # Windows 11 Fluent 主题、控件样式与 DWM 原生窗口属性
    aboutdialog.hpp/.cpp       # 关于与开发者信息对话框
data/
  en/                          # 英文原始数据（26 个文件）
  fr/                          # 法文原始数据（26 个文件）
  zh/                          # 简体中文汉化数据（26 个文件，行号与 en 严格一致）
packaging/
  app.qrc                      # 嵌入的应用图标与控件图标资源
  windows.rc                   # Windows VERSIONINFO 与图标资源
  installer.nsi                # NSIS 简体中文安装包脚本（支持 x64 / ARM64）
  icons/                       # 应用 .ico 与界面箭头等图标资源
scripts/
  build-windows.sh             # macOS 交叉编译 Windows x64 / ARM64 版本脚本
CMakeLists.txt                 # 原生 Qt 6 CMake 构建配置
tests/
  test_core.cpp                # 核心数据读取与存档往返测试
AUTHORS.md / NOTICE / CHANGELOG.md / LICENSE
```

## 构建方法

### 原生构建（Windows / macOS / Linux，Qt 6）

安装 Qt 6（Core、Gui、Widgets）并使用 CMake：

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

### 在 macOS 上交叉编译 Windows 版本

```bash
# 同时构建 x64 与 ARM64 便携版和安装包
./scripts/build-windows.sh all

# 仅构建指定架构
./scripts/build-windows.sh x64
./scripts/build-windows.sh arm64
```

需要准备：

- **x64**：`x86_64-w64-mingw32-g++`（Homebrew `mingw-w64`）与 Qt 6.9.3 MinGW x86_64 SDK（`qtbase` + 匹配的 MinGW 运行时 DLL）
- **ARM64**：`llvm-mingw` 的 `aarch64-w64-mingw32-clang++` 与为 `aarch64-w64-mingw32` 构建的 Qt 6.9.3 qtbase（Core、Gui、Widgets）
- **通用**：与目标 Qt 版本匹配的宿主机 `moc` / `rcc`（默认查找 `/tmp/qt693-mac/libexec/moc`，回退到 Homebrew Qt）、`zip` 与 `makensis`

可用环境变量覆盖路径：`QT_WIN_DIR`、`CXX`、`WINDRES`、`MOC`、`RCC`、`LLVM_MINGW_ROOT`。

## 致谢与许可

- 原项目：[gocario/mh3u-se](https://github.com/gocario/mh3u-se)（原始开发者：**gocario**）
- 简体中文汉化、Windows 11 UI 重构与 Windows 版本维护：**Resher**（[gitea.resher.top/Resher/mh3u-se](https://gitea.resher.top/Resher/mh3u-se)）
- 本项目以 GPL-3.0-or-later 许可发布，详见 [LICENSE](LICENSE) 与 [NOTICE](NOTICE)
- 本软件为第三方存档编辑工具，与 CAPCOM / Nintendo 无任何关联
