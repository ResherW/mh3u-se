# Contributing / 参与贡献

感谢你关注 **MH3U Save Editor（简体中文汉化版）**！
本仓库基于 [gocario/mh3u-se](https://github.com/gocario/mh3u-se) 维护，同时托管在 [Gitea](https://gitea.resher.top/Resher/mh3u-se) 与 [GitHub](https://github.com/ResherW/mh3u-se)。
在提出问题或提交代码前，请先阅读本指南与 [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md)。

## 行为准则

参与本项目即表示你同意遵守 [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md)。

## 报告问题与建议

- **Bug 报告 / 功能建议**：请使用仓库的 Issue 模板（`.github/ISSUE_TEMPLATE/`），并填写平台、版本、发行渠道与复现步骤。
- **安全问题**：请勿在公开 Issue 中披露，按 [SECURITY.md](SECURITY.md) 私密报告。
- **上游核心问题**：原始 C++ 核心逻辑来自 [gocario/mh3u-se](https://github.com/gocario/mh3u-se)，涉及上游行为的修复请同时说明是否与上游一致。

## 分支与发布模型

- 默认分支为 `main`，保持可构建、可测试。
- 功能与修复请从 `main` 创建短期分支，例如：
  - `feat/<short-description>`
  - `fix/<short-description>`
  - `docs/<short-description>`
- 版本号遵循 [Semantic Versioning 2.0.0](https://semver.org/spec/v2.0.0.html)（`MAJOR.MINOR.PATCH`）。
- 发布时在 `main` 上创建**带注释的标签**（annotated tag），例如 `git tag -a v1.5.0 -m "MH3U Save Editor 简体中文汉化版 v1.5.0"`，并同步更新 [CHANGELOG.md](CHANGELOG.md)（遵循 [Keep a Changelog](https://keepachangelog.com/en/1.1.0/)）。
- 发布二进制与安装包只通过 Releases 发布，**不要提交到 Git 仓库**（`dist/`、`build*/`、`.build/` 已在 `.gitignore` 中忽略）。

## 提交规范（Conventional Commits）

所有提交信息与 Pull Request 标题必须符合 [Conventional Commits 1.0.0](https://www.conventionalcommits.org/zh-hans/v1.0.0/)：

```text
<type>(<scope>)!: <subject>

[optional body]

[optional footer]
```

- **type**（必填）：`feat`、`fix`、`docs`、`style`、`refactor`、`perf`、`test`、`build`、`ci`、`chore`、`revert`
- **scope**（可选）：`macos`、`windows`、`core`、`data`、`packaging`、`ci`、`docs`、`release` 等
- **subject**：简洁描述改动（中文或英文均可）
- **破坏性变更**：在 type/scope 后加 `!` 并在 footer 写 `BREAKING CHANGE: ...`

示例：

```text
feat(macos): 新增 Liquid Glass 样式与 Universal 打包脚本
fix(windows): 修复编辑对话框取消时未回滚数据的问题
docs(readme): 补充 macOS 双发行版本下载与校验说明
ci: 新增核心测试与汉化数据一致性检查工作流
```

PR 标题会由 CI 自动校验是否符合上述格式。

## 开发环境与测试

### 1. 核心数据与存档往返测试（C++17，跨平台）

```bash
g++ -std=c++17 -O2 \
  -I "app/MH3U Save Editor/MH3U Save Editor" \
  "app/MH3U Save Editor/MH3U Save Editor/mh3u_ds.cpp" \
  "app/MH3U Save Editor/MH3U Save Editor/mh3u_se.cpp" \
  tests/test_core.cpp -o /tmp/mh3u_test_core
/tmp/mh3u_test_core
```

测试必须在仓库根目录运行（需要读取 `data/zh/`）。

### 2. macOS（SwiftUI Universal）

要求 macOS 15+ SDK，建议在 macOS 26/27 + Xcode 26/27 上构建（Liquid Glass API 需要 macOS 26+ SDK）：

```bash
swift build
./scripts/build-macos.sh all        # 生成 Gitea / GitHub 两版 DMG + ZIP
./scripts/build-macos.sh gitea      # 仅构建指定发行版

# 命令行自检（需要一份 35328 字节的 MH3U 存档 user1/2/3）
"dist/.macos-work/Gitea/MH3U Save Editor.app/Contents/MacOS/MH3USaveEditor" --version
"dist/.macos-work/Gitea/MH3U Save Editor.app/Contents/MacOS/MH3USaveEditor" --selftest /path/to/user1
arch -x86_64 "dist/.macos-work/Gitea/MH3U Save Editor.app/Contents/MacOS/MH3USaveEditor" --selftest /path/to/user1
```

### 3. Windows（Qt 6，x64 / ARM64）

参考 [README.md](README.md) 的「构建方法」：

```bash
./scripts/build-windows.sh all
wine "dist/MH3U-Save-Editor-zh-CN-win64-portable/MH3U Save Editor GUI.exe" --version
wine "dist/MH3U-Save-Editor-zh-CN-win64-portable/MH3U Save Editor GUI.exe" --check
```

## 代码与数据约定

- **共享核心**：`app/MH3U Save Editor/MH3U Save Editor/` 为 C++17 跨平台核心，macOS 与 Windows 共用；修改数据结构或存档偏移时请同步检查 Swift 桥接层（`app/macos/Sources/MH3UCoreBridge/`）与 `tests/test_core.cpp`。
- **汉化数据**：`data/zh/` 共 26 个文件，行数与行号必须与 `data/en/` **严格一致**（CI 会校验），不要增删行，也不要修改 ID 顺序。
- **macOS SwiftUI**：新 API 请使用 `if #available(macOS 26.0, *)` 保护并提供系统材质回退；保持浅色 / 深色自动适配与键盘快捷键一致。
- **Windows Fluent UI**：保持 Qt 6 兼容与 Win11 主题（`win11theme.*`）配色、字体、圆角与深浅色自动切换。
- **编码**：所有文本使用 UTF-8（无 BOM）、LF 换行；C++ 源码保持 UTF-8，字符串使用 `u8` 或 `QString::fromUtf8` 处理中文。
- **许可证头与署名**：保留原始作者 `gocario` 的版权声明；新增文件请保持 `NOTICE`、`AUTHORS.md` 与实际维护者信息一致。本项目以 GPL-3.0-or-later 发布，提交贡献即表示同意以相同许可证发布。

## Pull Request 流程

1. Fork 仓库（或直接在维护者分支上开发），从 `main` 创建主题分支。
2. 提交前运行相关测试（核心测试 / macOS `--selftest` / Windows `--version`、`--check`）。
3. 更新相关文档与 [CHANGELOG.md](CHANGELOG.md)（如用户可见变更）。
4. 按 [`.github/PULL_REQUEST_TEMPLATE.md`](.github/PULL_REQUEST_TEMPLATE.md) 填写 PR 描述，确认标题符合 Conventional Commits。
5. 确保 CI 全部通过，等待维护者审查。

## 签署（可选）

建议使用 `git commit -s` 添加 `Signed-off-by` 行，表示你同意 [Developer Certificate of Origin](https://developercertificate.org/) 并有权以 GPL-3.0-or-later 提交该贡献。
