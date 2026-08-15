# AGENTS.md

本文件只放模板仓库中的 agent 执行规则和稳定入口。动态项目状态、阶段目标和 todo 放在 `docs/current/`。

## 必读入口

- `README.md`
- `docs/current/README.md`
- `docs/current/state.md`
- `docs/base/README.md`
- `docs/base/workflow/build-workflow.md`
- `docs/base/workflow/reuse-guide.md`
- `docs/base/workflow/cpp-qt-code-style.md`
- `docs/base/workflow/git-commit-message.md`

## 协作规则

- 默认只运行 non-UI 测试；UI 由用户手动验收，除非用户明确要求，不自动运行 UI 测试。
- 构建、测试、安装、运行和发布优先使用 `tools/*.py`。
- Qt 路径通过 `tools/kits.local.json` 或 `--qt-dir` 提供，不写死本机绝对路径。
- 修改 `tools/kits.local.json` 后先运行 `python tools\presets.py generate`。
- C++/Qt 改动保持小步、按文件边界控制范围，不做无关重构。
- 不新增不必要的第三方依赖；优先复用 `base/`、CMake helper 和标准库。
- 不覆盖或回退用户已有改动。
- 文档默认使用中文；README 只做入口地图，详细内容放 `docs/`。

## Git

- 只有用户明确要求时才执行 commit、merge、push、tag 或分支操作。
- 提交前确认 `git status --short --branch`，只提交本次任务相关文件。
- 提交前确认 `git config --get core.hooksPath` 为 `.githooks`。
- 提交信息遵循 `docs/base/workflow/git-commit-message.md`，正文使用连续 `- ` bullet。

## 技巧偏好

- 先找现有 helper 和共享入口，再决定是否新增代码。
- 修 bug 优先修共享根因，不在每个调用方重复补丁。
- 不为一个实现预先增加接口、工厂或配置抽象。
- 非平凡逻辑留下一个可运行的最小检查或测试。

## Hooks

- `pre-commit` 只检查暂存 C/C++ 文件的 clang-format。
- `commit-msg` 检查 Conventional Commits 标题和正文格式。
- Hook 不跑完整构建、不跑测试、不检查文档和资源。
