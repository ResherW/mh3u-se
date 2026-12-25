## 变更说明 / Summary

<!-- 简要说明本 PR 的目的与主要改动，并关联相关 Issue（如 Fixes #123）。 -->

## 变更类型 / Type of Change

- [ ] `feat` 新功能
- [ ] `fix` 问题修复
- [ ] `docs` 文档更新
- [ ] `refactor` 重构（不改变行为）
- [ ] `perf` 性能优化
- [ ] `test` 测试相关
- [ ] `build` / `ci` / `chore` 构建、CI 或仓库维护
- [ ] 破坏性变更（请在下方说明并确保标题含 `!`）

## 涉及平台 / Platforms

- [ ] 共享核心（C++17）
- [ ] macOS SwiftUI（arm64 / x86_64）
- [ ] Windows（x64）
- [ ] Windows（ARM64）
- [ ] 汉化数据 `data/zh/`
- [ ] 打包脚本 / 安装包 / 文档

## 测试与验证 / Testing

请说明你实际执行的验证，并附关键输出：

- [ ] 核心测试通过：`tests/test_core.cpp` 输出 `CORE TESTS PASSED`
- [ ] 汉化数据与 `data/en/` 行数、行号一致（26 个文件）
- [ ] macOS：`./scripts/build-macos.sh all` 成功；arm64 与 `arch -x86_64` 下 `--selftest` 通过
- [ ] macOS：`--version` 输出正确，`codesign --verify` 通过
- [ ] Windows x64：`--version`、`--check` 通过（Wine 或真实 Windows）
- [ ] Windows ARM64：PE 架构 / 依赖 DLL / VERSIONINFO 校验通过（如适用）
- [ ] 未包含构建产物、安装包或个人存档（仅提交源码 / 资源 / 文档）

## 截图 / Screenshots

<!-- UI 改动请附上浅色与深色模式截图（如适用）。 -->

## 检查清单 / Checklist

- [ ] 提交信息与 PR 标题符合 [Conventional Commits](https://www.conventionalcommits.org/zh-hans/v1.0.0/)
- [ ] 已更新相关文档与 `CHANGELOG.md`（用户可见变更）
- [ ] 保留原始作者 `gocario` 的署名与 GPL-3.0-or-later 许可声明
- [ ] 已阅读 [CONTRIBUTING.md](../CONTRIBUTING.md) 与 [CODE_OF_CONDUCT.md](../CODE_OF_CONDUCT.md)
