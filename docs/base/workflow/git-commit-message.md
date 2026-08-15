# Git Commit Message

本仓库使用 `.githooks/commit-msg` 约束提交信息，目标是让历史记录能快速看出每次提交的主题、改动内容和验证结果。

## 启用 hook

每个工作副本需要手动启用一次：

```powershell
git config core.hooksPath .githooks
```

## 格式

提交信息使用 Conventional Commits 标题，正文使用连续 bullet：

```text
feat(scope): concise summary

- First detail item.
- Second detail item that is long enough to wrap onto the next line with
  two-space indentation.
- Verify with python tools\test.py --kit qt5_15_2_msvc2019_x64-debug.
```

允许的 type：

```text
feat, fix, docs, style, refactor, perf, test, build, ci, chore, revert
```

规则：

- 第一行必须是 Conventional Commits 标题。
- scope 可选，只使用小写字母、数字和 `-`。
- 标题摘要必填，长度不超过 72 个字符。
- 如果有正文，第 2 行必须为空行。
- 正文从第 3 行开始只能使用 `- ` bullet，或两个空格缩进的续行。
- bullet 必须连续书写，中间不插空行，也不夹普通段落。
- 正文每行不超过 80 列；超过时在词边界换行，续行用两个空格缩进。
- 不在同一行写多个 bullet。

## Agent 提交要求

Agent 只有在用户明确要求提交时才执行 `git commit`。

提交前必须先确认：

- `git status --short --branch`，确认只提交本次任务相关文件。
- 需要提交的文件属于同一主题；不把无关文档、格式化、临时文件混进同一个提交。
- 按任务风险运行对应验证；未验证时在最终汇报和提交正文里说明原因。
- 非平凡提交必须写正文，正文用连续 `- ` bullet。

提交信息正文建议覆盖：

- 为什么改：问题、目标或边界。
- 改了什么：主要模块、行为、文档或工具变化。
- 怎么验证：实际运行的命令和结果。
- 没验证什么：手动 UI、硬件、真实导出等延期项。

示例：

```text
fix(editor): keep secondary view settings consistent

- Keep secondary view settings consistent with the primary view.
- Update the related workflow and non-UI test coverage.
- Verify with python tools\test.py --kit qt5_15_2_msvc2019_x64-debug.
- Leave platform-specific manual acceptance for the owning product team.
```

## Hook 边界

`commit-msg` 只拒绝不合规信息，不自动改写 message。

`pre-commit` 只检查暂存 C/C++ 文件的 clang-format，不跑构建和测试。
