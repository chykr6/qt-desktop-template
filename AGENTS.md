# AGENTS.md

本文件只放当前仓库的 agent 执行规则和稳定入口。详细规则放在 `.agents/rules/`，工程知识放在 `docs/`。不在文档里维护会过期的动态状态，需要追溯时看 `git log`。

## 必读入口

- 仓库入口：`README.md`
- agent 上下文与规则：`.agents/README.md`
- Agent 上下文加载入口：`.agents/context/README.md`
- 文档地图：`docs/README.md`
- base 工程资产：`docs/base/README.md`
- 构建测试工作流：`docs/base/workflow/build-workflow.md`
- 工程复用指南：`docs/base/workflow/reuse-guide.md`
- 文档边界：`docs/base/documentation-boundaries.md`

## 协作规则

- 测试：
  - 默认只跑 non-UI 测试。
  - UI 代码由用户手动测试，不要自动跑 UI 测试，除非用户明确要求。
- Git：
  - 提交、推送、分支、tag 的边界见 `.agents/rules/git-workflow.md`。
  - 提交信息规范见 `.agents/rules/git-commit-message.md`。
- 工具链：
  - 能用 `tools/*.py` 完成 build/test/install/run/release，就用这些脚本。
  - 不要手写绝对路径去找编译器、Qt、CTest、windeployqt，除非用户明确要求做底层诊断。
- 构建：
  - Qt 路径通过 `tools/kits.local.json` 或 `--qt-dir` 指定，不要把本机 Qt 版本路径写死成项目要求。
  - 修改 `tools/kits.local.json` 后，先跑 `python tools\presets.py generate`。
- 代码改动：
  - C++/Qt 改动默认小步进行，按文件边界控制范围，不做无关重构。
  - 代码规范见 `.agents/rules/cpp-qt-code-style.md`。
  - 不新增不必要的第三方依赖；优先复用 `base/`、CMake helper 和标准库。
  - 不覆盖或回退用户已有改动。
  - 非平凡逻辑留下一个可运行的最小检查或测试。
- 文档改动：
  - README 只做地图，不写百科。
  - 仓库自己的文档统一用中文描述。
  - 稳定规则放 `.agents/rules/`，知识类资料放 `docs/`。
  - 文档边界和复用后的交接见 `.agents/rules/documentation.md`。
  - 产品资料放 `docs/products/<product>/`，仅在产品需要时创建。
  - 过期资料不继续维护；需要追溯时查 Git 历史。
- TODO：
  - 代码中的 TODO/FIXME 允许保留，但按 `.agents/rules/todo.md` 写成可追踪、可执行的任务。
  - 不在 `.agents/context/` 或文档中维护动态待办镜像。
- 输出：
  - 例行进度更新保持很短。
  - 文档整理、设计讨论、仓库结构调整类任务，按阶段输出；用户要求一口气执行时再连续完成。
  - 已明确批准的实现任务，可连续执行到验证完成。

## Git Hooks

- 本仓库 hook 放在 `.githooks/`；每个工作副本需要手动启用一次：

```powershell
git config core.hooksPath .githooks
```

- `pre-commit` 只检查暂存 C/C++ 文件的 clang-format。
- `commit-msg` 检查 Conventional Commits 标题和正文格式。
- Hook 不跑完整构建、不跑测试、不检查文档和资源。
