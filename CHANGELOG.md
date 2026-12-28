# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.5.2] - 2026-12-28

### Changed / 变更
- **以 `chinese-3g` 汉化补丁为基准全面优化统一简体中文译名**（22 份数据表，共更新 3,985 处词条，零增删行，严格与 `data/en` 一一对齐）
  - 从 `ID_arena_eng.arc` 提取并还原 3DS 自定义字体映射（1,374 个唯一汉字经 Apple Vision 词组识别多数投票 + 34 个分歧/漏检字逐字目视核验）
  - 统一武器/防具类型术语（`大锤`→`重锤`、`斩击斧`→`斩斧`、`双刀`→`双剑`、`头甲`→`头盔`、`臂甲`→`腕甲`）及护石、技能、道具与装备名
  - 统一繁体/日文异体字为简体中文，全角 ASCII 数字/字母统一为半角，间隔号统一为 `·`，并清理残留 `ダミー` 占位符
  - `jewels.txt` 同步自更新后的 `items.txt`（兼容 `en` 拼写笔误别名）
- 版本号升级至 `1.5.2`（Windows x64 / ARM64 与 macOS Universal 同步重新构建）

## [1.5.1] - 2026-12-25

### Fixed / 修复
- **Windows x64 切换语言卡死 / 打开存档崩溃**：改用与 Qt 6.9.3 官方 MinGW x64 构建一致的 MinGW-w64 GCC 13.1.0（posix-seh，MSVCRT）工具链，替换原先误用的 UCRT 工具链（Homebrew GCC 16）。此前可执行文件导入 `api-ms-win-crt-*`，而随包 Qt DLL 依赖 `msvcrt.dll`，同一进程存在两套 C 运行库与堆，关闭对话框 / 创建原生对话框时发生堆破坏（`0xC0000005` / `0xC0000374`），表现为切换语言后卡死与打开存档崩溃。`scripts/build-windows.sh` 现强制校验 x64 可执行文件仅导入 `msvcrt.dll`
- **数据语言切换失败时的空指针崩溃**：`MH3U_DS::readData()` 改为原子加载（全部 26 个数据表读取成功后才替换旧数据），失败时保留原语言数据；「选项」切换失败会弹窗提示并保持当前语言，切换成功后立即刷新概览
- **Windows 10 兼容性**：仅在 Windows 11（build ≥ 22000）启用 `windows11` 样式与 Win11 专属 DWM 属性（圆角、标题栏 / 边框 / 文字颜色）；Windows 10 回退 `windowsvista`（不可用时 Fusion）样式，仅应用沉浸式深色标题栏
- 编辑对话框对空数据表增加保护，避免在数据文件缺失时解引用空指针
- **新增运行日志**：`%LOCALAPPDATA%\MH3U Save Editor\logs\mh3u-se.log`（不可写时回退到程序目录 `logs\mh3u-se.log`），记录启动环境、存档读取 / 保存、语言切换，并在原生崩溃（访问冲突 / 堆损坏）时写入异常代码、模块偏移与调用栈

### Changed / 变更
- 版本号升级至 `1.5.1`（Windows 与 macOS 同步重新构建）

## [1.5.0] - 2026-12-25

### Added / 新增
- **macOS 27 原生 SwiftUI 版本（Universal：Apple Silicon + Intel）**
  - 新增 `app/macos/` SwiftUI 应用与 `Package.swift`，通过 ObjC++ 桥接层（`MH3UCoreBridge`）复用原版 C++ 存档读写与数据表核心
  - 原生 `NavigationSplitView` 侧边导航、概览仪表盘卡片、`Form(.formStyle(.grouped))` 分组编辑面板与 Sheet 弹窗
  - macOS 26/27 原生 **Liquid Glass** 样式：`.glassEffect` 卡片 / 徽章 / 提示、`.glass` 与 `.glassProminent` 按钮、SF Symbols 与系统字体，浅色 / 深色自动跟随系统；macOS 15–25 自动回退系统材质
  - 完整功能对等：角色信息、剑士背包、枪手背包、物品箱、装备箱、护石 / 防具 / 武器 / 通用装备编辑器、数据语言切换、关于与开发者信息
  - 取消或关闭编辑 Sheet 自动回滚草稿；支持 ⌘O / ⌘S / ⇧⌘S 与菜单栏命令
  - `--version`、`--help`、`--selftest <savefile>` 命令行模式，含数据表、SF Symbols、32 位保存往返校验
- **双发行版本（Gitea / GitHub）**
  - `scripts/build-macos.sh` 一次生成 Gitea 版与 GitHub 版 DMG 与 ZIP 安装包（`...-macOS-universal-Gitea` / `...-macOS-universal-GitHub`）
  - 两个版本仅在「关于」页面、发行标识与主仓库链接上区分，功能完全一致
  - 应用图标 `AppIcon.icns`（16–1024 多尺寸）与 `Info.plist` 模板
- **代码仓库规范化**
  - 新增 `CONTRIBUTING.md`、`SECURITY.md`、`CODE_OF_CONDUCT.md`、`.github/` Issue / PR 模板与 macOS CI 工作流
  - 新增 `.gitattributes`、`.editorconfig`；采用 Conventional Commits 与 Keep a Changelog / SemVer 规范

### Changed / 变更
- 版本号统一升级至 `1.5.0`（Windows 与 macOS 同步发布）
- Windows 版「关于」对话框新增 GitHub 仓库入口，并更新 macOS 与 Windows 跨平台维护者说明
- Windows x64 / ARM64 安装包与便携版使用 `1.5.0` 重新构建
- `README.md` 重写为 macOS + Windows 双平台说明，补充双发行渠道、下载校验与构建指南

## [1.4.0] - 2026-12-25

### Added / 新增
- **Windows 11 Fluent Design (WinUI 3) 界面重构**
  - 主窗口改为 NavigationView 风格侧边导航 + 概览仪表盘卡片布局
  - 全部编辑对话框统一为 ContentDialog 风格：标题、说明、卡片内容、右下角「取消 / 保存」按钮
  - 采用 Windows 11 字体排版（Segoe UI Variable / Microsoft YaHei UI）与 Fluent 浅色 / 深色配色，自动跟随系统颜色模式切换
  - Windows 原生 DWM 窗口效果：圆角窗口、沉浸式深色标题栏、标题栏 / 边框 / 文字颜色与 Mica 表面配色一致
  - 新增应用图标与矢量风格导航图标，所有控件加入圆角、悬停 / 按下 / 焦点 / 禁用状态
  - 背包 / 物品箱 / 装备箱格子重新排布，并增加道具名称、装备名称悬停提示
- **开发者信息与标准致谢**
  - 新增「关于」对话框，按标准格式展示原始开发者 `gocario`（上游 GitHub 仓库）与简体中文汉化 / Windows 维护者 `Resher`（Gitea 仓库）
  - 新增 `AUTHORS.md`、`NOTICE`、`CHANGELOG.md`（Keep a Changelog 格式）
  - Windows 可执行文件与安装包加入标准 `VERSIONINFO` 资源（公司、版权、原项目与本地化仓库链接、应用图标）
  - 新增 `--version` 命令行参数输出应用版本、作者与许可证信息
- **Windows ARM64 原生版本**
  - 新增 `MH3U-Save-Editor-zh-CN-winarm64-portable.zip` 便携版与 `MH3U-Save-Editor-zh-CN-arm64-Setup.exe` 安装包
  - 使用 llvm-mingw (aarch64-w64-mingw32) 与 Qt 6.9.3 ARM64 构建
- **交互改进**
  - 对话框支持「保存 / 取消」：取消或关闭窗口会还原原始数据，避免误改存档
  - 保存对话框默认定位到当前存档路径；保存成功后概览页显示保存位置
  - 概览页显示当前存档路径、角色名、金钱、莫加点数与角色外观摘要

### Changed / 变更
- 版本号升级至 `1.4.0`
- 安装包按架构区分安装目录、开始菜单目录、快捷方式与卸载注册表项，支持在同一台 ARM64 Windows 设备上并存 x64 与 ARM64 版本
- 安装包与卸载程序改用应用图标，安装 / 卸载注册表写入 64 位视图
- 构建脚本 `scripts/build-windows.sh` 支持 `x64`、`arm64`、`all` 三种目标

### Fixed / 修复
- 修复对话框取消 / 关闭时无法回滚修改的问题
- 修正装备箱点击格子时对话窗口未释放引发的内存泄漏

## [1.3.0] - 2026-12-25

### Added / 新增
- 完整简体中文数据表 `data/zh/`（26 个数据文件，5242 行），行号与 ID 映射与 `data/en/` 严格一致
- 图形界面全量简体中文汉化，默认语言为简体中文，保留 English / Français 切换
- 新增原生 Qt 6 `CMakeLists.txt`、Windows 交叉编译脚本 `scripts/build-windows.sh` 与 NSIS 中文安装包脚本 `packaging/installer.nsi`
- 新增 `--check` 自检参数与核心测试 `tests/test_core.cpp`

### Fixed / 修复
- 修复数据读取固定 32 字节缓冲区导致 UTF-8 中文截断与越界问题
- 修复 Qt 6 移除 `QSignalMapper` 导致的编译问题
- 修复防具 / 武器第三装饰珠误用第一装饰珠下拉框的问题
- 修复 `MH3U_DS::deleteData()` 中 `_gsWeapons` 未释放与 `_hWeapons` 重复释放的问题
- 存档读写改用 `std::filesystem::u8path`，支持中文路径，并校验存档大小（0x8A00 = 35328 字节）
- 修复角色名 10 字节上限的 UTF-8 安全截断与空字符终止

### Windows Packages / Windows 发布包
- `MH3U-Save-Editor-zh-CN-Setup.exe`（x64 安装包）
- `MH3U-Save-Editor-zh-CN-win64-portable.zip`（x64 便携版）

## Upstream

- [gocario/mh3u-se](https://github.com/gocario/mh3u-se) `v1.2c` — original project.
