# Third-Party Sources

Place local third-party source trees here.

## spdlog

Download `spdlog` source and place the extracted tree at:

```text
third_party/spdlog/
```

The directory must contain `CMakeLists.txt`, for example:

```text
third_party/spdlog/CMakeLists.txt
third_party/spdlog/include/spdlog/spdlog.h
```

If the source is kept somewhere else, configure CMake with:

```powershell
cmake -B build-msvc -G Ninja -DSPDLOG_SOURCE_DIR="X:/path/to/spdlog"
```
