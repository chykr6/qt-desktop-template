# 工程不变量

以下约束是跨任务的稳定事实。修改前应先确认不会破坏它们；确实需要改变时，必须同步更新代码、测试和对应文档。

## 分层

- `base` 只依赖通用 Qt 能力和允许的第三方基础库，不包含产品头文件、产品资源、产品协议或产品策略。
- 产品层可以依赖 `qt_base`，但 `base` 不能反向依赖产品层。
- 产品业务设置、日志分类、文件格式、设备协议和 UI 策略放在产品层。
- `docs/base/` 只描述可跨产品复用的知识；产品资料放在 `docs/products/<product>/`。

## CMake 和产品选项

- 共享默认值在 `cmake/ProjectOptions.cmake`，产品覆盖在产品目录的 `ProductOptions.cmake`。
- `APP_PRODUCT_DIR` 相对路径以仓库根目录为基准，也允许使用绝对路径。
- 产品身份通过 `APP_*` 变量传递；不要把产品专用配置硬编码到 `base`。
- `CMakePresets.json` 不写本机 Qt 路径；本机路径只进入 `tools/kits.local.json` 和生成的 `CMakeUserPresets.json`。

## Qt 和测试

- 支持矩阵是 Qt 5.15.2（x64 / x86）和 Qt 6.8.3（x64），默认开发配置使用 Qt 5.15.2 x64。
- 新增 Qt/C++ 代码默认同时兼容 Qt 5.15.2 和 Qt 6.8.3。
- 自动测试默认只运行 non-UI 测试；UI 测试需要明确要求或由产品团队手动验收。

## Git 和本机文件

- 提交、推送、分支和 tag 只有在用户明确要求时执行。
- `tools/kits.local.json`、`CMakeUserPresets.json`、`build/`、`release/` 和本机编辑器配置不提交。
- 不用 Agent 上下文记录当前进度或待办状态；进度通过 Git 历史、Issue 或任务系统追踪。
