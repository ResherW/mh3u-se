# Security Policy / 安全策略

## Supported Versions / 支持的版本

| Version | Supported | Notes |
| --- | --- | --- |
| 1.5.x | ✅ | 当前受支持版本（macOS Universal 与 Windows x64 / ARM64） |
| 1.4.x | ⚠️ 仅接受严重问题报告 | 建议升级到 1.5.x |
| < 1.4 | ❌ | 不再维护 |

## Reporting a Vulnerability / 报告安全问题

请**不要**在公开 Issue、PR 或讨论区披露漏洞细节。

请通过以下任一私密渠道报告：

1. **GitHub Security Advisory**：在 [ResherW/mh3u-se](https://github.com/ResherW/mh3u-se) 仓库页面选择 **Security → Report a vulnerability**（私密漏洞报告）。
2. **维护者邮箱**：`resher@resher.top`（邮件主题请注明 `[mh3u-se Security]`）。

报告内容建议包含：

- 受影响的版本、发行渠道（Gitea / GitHub）与平台（macOS / Windows x64 / Windows ARM64）
- 问题类型与影响（例如越界读写、崩溃、存档损坏、任意代码执行等）
- 复现步骤、最小化样例或 PoC（如涉及个人存档，请先备份并脱敏）
- 可能的修复建议（可选）

我们会在收到报告后尽快确认，并在修复发布后于 [CHANGELOG.md](CHANGELOG.md) 与 Release Notes 中致谢（如你希望匿名请说明）。

## Scope / 范围与说明

- 本工具用于解析和修改《怪物猎人3G HD / Monster Hunter 3 Ultimate》的 `user1` / `user2` / `user3` 存档文件（35328 字节）。**不可信的存档文件属于攻击面**：核心解析、数据表读取、Swift/ObjC++ 桥接层与文件写入路径的安全问题均在范围内。
- 请只使用你自己合法拥有的存档文件。修改存档前请务必备份原始文件；存档损坏风险由使用者自行承担。
- 本软件为第三方非官方工具，与 CAPCOM / Nintendo 无任何关联。
- 构建产物（macOS 版为 ad-hoc 签名、未经过 Apple Developer ID 公证）可能触发系统 Gatekeeper / SmartScreen 提示；请仅从本仓库的 Gitea Releases 或 GitHub Releases 下载，并核对 `SHA256SUMS.txt`。
- 上游原始项目 [gocario/mh3u-se](https://github.com/gocario/mh3u-se) 的安全问题也建议同时反馈给上游。

## Disclosure / 披露政策

在修复版本发布前，请给予维护者合理的修复时间（通常为 30 天内），避免公开披露。修复发布后，我们会发布安全公告并在新版本 Release Notes 中说明。
