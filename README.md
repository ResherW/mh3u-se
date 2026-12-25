# MH3U Save Editor（简体中文汉化版）

基于 [gocario/mh3u-se](https://github.com/gocario/mh3u-se) 移植并汉化的《怪物猎人3G HD / Monster Hunter 3 Ultimate》（3DS / Wii U）存档查看与编辑工具。

本项目在保留原版存档读写逻辑与数据结构的基础上，完成了 **简体中文界面汉化**、**全量游戏数据汉化**（道具、武器、防具、护石、技能、装饰珠等），并修复了原版在中文环境与 Windows 下的若干兼容性问题，提供开箱即用的 Windows 64 位安装包与便携版。

## 功能特性

- **角色信息**：性别、脸型、发型、名字、金钱、声线、莫加点数
- **背包与收纳**：剑士背包（3 页）、枪手背包（4 页）、物品箱（10 页 × 100 格）、装备箱（10 页 × 100 格）
- **装备编辑**：
  - 武器（大剑、片手剑、大锤、长枪、重弩、轻弩、太刀、斩击斧、铳枪、弓、双刀、狩猎笛）
  - 防具（头、胸、臂、腰、腿）
  - 护石（护石类型、孔数、2 个技能及技能值、3 个装饰珠）
  - 通用装备原始字节编辑
- **多语言支持**：内置 `简体中文`（默认）、`English`、`Français`，可在「选项」中切换数据语言
- **中文汉化**：
  - 全部界面按钮、标签、窗口标题、文件对话框与提示信息均已完成简体中文汉化
  - `data/zh/` 包含 26 个数据文件（共 5242 行），严格保持与原版 `data/en/` 一致的行号与 ID 映射
- **关键修复与增强**：
  - 修复原版数据读取固定 32 字节缓冲区导致长名称/UTF-8 中文截断与越界问题
  - 使用 `std::filesystem::u8path` 支持 Windows 中文路径读取与保存存档
  - 自动定位程序所在目录的 `data/` 目录，双击启动无需手动设置工作目录
  - 修复角色名 10 字节上限的 UTF-8 安全截断与空字符终止
  - 修复防具/武器编辑器中「第 3 装饰珠」读取时误用第 1 装饰珠下拉框的 bug
  - 修复 `MH3U_DS::deleteData()` 中 `_gsWeapons` 未释放与 `_hWeapons` 重复释放问题
  - 存档读取增加文件大小校验（至少 0x8A00 = 35328 字节）与缓冲区清零，避免损坏或过短文件导致异常
  - 使用 Qt 6 替换已移除的 `QSignalMapper`，支持现代 Qt6 工具链与静态链接 MinGW 运行时

## Windows 使用说明

### 安装版（推荐）
运行 `MH3U-Save-Editor-zh-CN-Setup.exe`，按向导安装到 `Program Files\MH3U Save Editor`，自动创建桌面与开始菜单快捷方式（含卸载程序）。

### 便携版
解压 `MH3U-Save-Editor-zh-CN-win64-portable.zip` 到任意目录，双击 `MH3U Save Editor GUI.exe` 即可运行，无需安装 Qt 或任何运行库。

> 请保持 `platforms/`、`styles/`、`*.dll` 与 `data/` 目录与可执行文件在同一目录下。

### 存档使用提示
1. 启动后点击「读取存档」，选择 3DS / Wii U 存档中的 `user1`、`user2` 或 `user3` 文件（大小应为 35328 字节）。
2. 读取成功后即可编辑角色信息、背包、物品箱与装备箱。
3. 编辑完成后点击「保存存档」，建议先备份原始存档后再覆盖写入。

## 目录结构

```text
app/
  MH3U Save Editor/            # 原版核心存档解析与数据读取（C++）
  MH3U Save Editor GUI/        # Qt GUI 前端（已汉化）
data/
  en/                          # 英文原始数据（26 个文件）
  fr/                          # 法文原始数据（26 个文件）
  zh/                          # 简体中文汉化数据（26 个文件，行号与 en 严格一致）
scripts/
  build-windows.sh             # macOS 交叉编译 Windows 64 位版本脚本
packaging/
  installer.nsi                # NSIS 简体中文安装包脚本
CMakeLists.txt                 # 原生 Qt6 CMake 构建配置
tests/
  test_core.cpp                # 核心数据读取与存档往返测试
```

## 构建方法

### 原生构建（Windows / macOS / Linux，Qt 6）
安装 Qt 6（Core、Gui、Widgets）并使用 CMake：

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

### 在 macOS 上交叉编译 Windows 64 位版本
需要：
- `x86_64-w64-mingw32-g++`（Homebrew `mingw-w64`）
- Qt 6.9.3 MinGW x86_64 SDK（`qtbase` + 匹配的 MinGW 运行时 DLL）
- 宿主机 `moc`（与目标 Qt 的 Q_MOC_OUTPUT_REVISION 一致）
- `zip` 与 `makensis`（用于生成便携包与 NSIS 安装包）

```bash
QT_WIN_DIR=/path/to/6.9.3/mingw_64 ./scripts/build-windows.sh
```

## 致谢与许可
- 原项目：[gocario/mh3u-se](https://github.com/gocario/mh3u-se)（GPL / 详见 `LICENSE`）
- 汉化与 Windows 打包：Resher 本地化整理
