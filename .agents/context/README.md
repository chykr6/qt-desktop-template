# Agent 上下文入口

本目录保存面向 Agent 的短上下文，不替代 `docs/` 中的完整工程知识。

## 加载顺序

所有任务先读取：

1. `project-map.md`：当前工程的模块、入口和资料位置。
2. `invariants.md`：不能被随意破坏的架构和工作流约束。
3. `glossary.md`：任务涉及产品层、base 层或构建术语时读取。

再按任务读取：

| 任务 | 追加读取 |
| --- | --- |
| C++/Qt 改动 | `.agents/rules/cpp-qt-code-style.md`、`docs/base/architecture/overview.md` |
| CMake、构建、测试 | `docs/base/workflow/build-workflow.md` |
| 产品设置或日志 | `docs/base/architecture/app-settings.md`、`docs/base/architecture/app-logging.md` |
| 文档改动 | `.agents/rules/documentation.md`、`docs/base/documentation-boundaries.md` |
| 代码审查 | 对应规则，以及任务要求覆盖的源文件和测试 |
| 提交、推送或分支操作 | `.agents/rules/git-workflow.md`、`.agents/rules/git-commit-message.md` |

## 产品上下文

模板仓库不在这里写具体业务知识。复用模板后，产品仓库可以增加：

```text
.agents/context/product-map.md
docs/products/<product>/
```

其中 `product-map.md` 只做产品资料的路由和稳定摘要，完整业务说明放在 `docs/products/<product>/`。不要把当前进度、待办列表、版本状态或临时排查记录放进本目录。
