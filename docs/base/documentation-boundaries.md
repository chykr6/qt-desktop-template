# 文档与目录边界

本文解决两个容易混淆的问题：模板仓库的说明放在哪里，以及复用模板后哪些内容应该留下。

## 三种仓库身份

同一套文件在模板仓库和产品仓库中的职责不同，不能只靠文件名判断：

| 身份 | 说明 | 典型入口 |
| --- | --- | --- |
| 模板仓库 | 维护共享骨架、示例产品和复用流程 | 根 `README.md`、`docs/base/workflow/reuse-guide.md` |
| 产品仓库 | 维护某个真实产品的代码、业务资料和发布记录 | 根 `README.md`、`docs/products/<product>/` |
| 本机工作区 | 保存 Qt 路径、生成 preset、构建产物和发布临时文件 | `tools/kits.local.json`、`CMakeUserPresets.json`、`build/` |

模板仓库的根 README 可以介绍模板；产品仓库的根 README 必须介绍产品。复用后如果根 README 仍然写着 `Qt Desktop Template`、`app/template_app` 或“如何生成新产品”，说明文档交接没有完成。

## 路径归属表

| 路径 | 归属 | 复用后的处理 |
| --- | --- | --- |
| `README.md` | 根入口 | 模板仓库保留模板说明；产品仓库替换为产品 README |
| `CHANGELOG.md` | 版本记录 | 模板仓库记录模板版本；产品仓库新建产品自己的变更记录 |
| `AGENTS.md`、`.agents/` | 工程规则 | 通用规则可以保留；产品约定不要写进共享规则 |
| `docs/README.md` | 文档地图 | 模板仓库使用模板地图；产品仓库按产品资料重写 |
| `base/`、`cmake/`、`tools/` | 共享工程层 | 保留；产品通过接口和参数使用，不把业务下沉 |
| `docs/base/` | 共享工程知识 | 保留；只描述可跨产品复用的内容 |
| `docs/base/workflow/reuse-guide.md` | 模板维护资料 | 复用完成后删除；只有继续维护模板时才保留 |
| `docs/base/templates/` | 模板文件 | 用完产品 README 模板后删除；不要作为产品文档目录 |
| `docs/products/<product>/` | 产品知识 | 按需创建，放业务、协议、格式、用户手册和决策记录 |
| `app/template_app/` | 模板示例产品 | 用脚手架生成真实产品后删除或仅保留为迁移参考 |
| `app/<product>/` | 产品代码和资源 | 保留并持续维护 |
| `tools/kits.local.json` | 本机配置 | 只保留本机，不提交 |
| `CMakeUserPresets.json`、`build/`、`release/` | 本机生成物 | 只保留本机，不提交 |
| `third_party/*/README.md` | 上游文档 | 按上游许可和版本维护，不强行改成项目文档 |

## 复用后的最小交接动作

在新产品仓库中完成以下动作，根 README 就不会继续冒充模板说明：

1. 用 `docs/base/templates/project-readme.md` 替换根 `README.md`，填写产品名称、用途、构建命令和发布方式。
2. 删除模板仓库的 `CHANGELOG.md`，新建产品自己的变更记录。
3. 运行 `tools/scaffold.py` 生成 `app/<product>/`，确认 `ProductOptions.cmake` 的产品身份。
4. 删除 `app/template_app/`，除非确实需要保留示例作为迁移参考。
5. 产品资料放到 `docs/products/<product>/`，不要把业务说明追加到 `docs/base/`。
6. 清理 README、CI 和脚本中的模板产品名、示例路径和示例组织信息。
7. 如果产品仓库不再维护模板，删除 `docs/base/workflow/reuse-guide.md` 和 `docs/base/templates/`，并重写 `docs/README.md`、`AGENTS.md` 中对应的模板入口。

## 判断规则

- 换一个产品仍然成立：放在共享层或 `docs/base/`。
- 只有当前产品能解释：放在产品代码或 `docs/products/<product>/`。
- 只服务于本机：放在被忽略的本机配置或生成目录。
- 只描述模板如何被复用：放在模板仓库的 `docs/base/workflow/reuse-guide.md`，不要复制成产品用户手册。
