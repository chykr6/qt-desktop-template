# 第三方源码

本地第三方源码树放在这里。模板已内置 `spdlog` 和 `nlohmann_json`，不需要再下载。

## spdlog

如果改用别处维护的 `spdlog` 源码，解压到：

```text
third_party/spdlog/
```

目录必须包含 `CMakeLists.txt`，例如：

```text
third_party/spdlog/CMakeLists.txt
third_party/spdlog/include/spdlog/spdlog.h
```

如果源码放在其他位置，用 CMake 变量指向它：

```powershell
cmake -B build-msvc -G Ninja -DSPDLOG_SOURCE_DIR="X:/path/to/spdlog"
```
