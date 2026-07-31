set(SPDLOG_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/spdlog" CACHE PATH "Path to local spdlog source tree")
if(NOT EXISTS "${SPDLOG_SOURCE_DIR}/CMakeLists.txt")
    message(FATAL_ERROR
        "Local spdlog source was not found.\n"
        "Download spdlog source and place it at:\n"
        "  ${CMAKE_CURRENT_SOURCE_DIR}/spdlog\n"
        "Or configure with -DSPDLOG_SOURCE_DIR=<path-to-spdlog-source>."
    )
endif()

add_subdirectory("${SPDLOG_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/spdlog" EXCLUDE_FROM_ALL)

add_library(rcfx_nlohmann_json INTERFACE)
add_library(nlohmann_json::nlohmann_json ALIAS rcfx_nlohmann_json)
target_include_directories(rcfx_nlohmann_json INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/nlohmann_json/single_include"
)
