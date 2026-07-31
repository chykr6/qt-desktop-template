set(BASE_SOURCES
    app_base_context.h
    app_base_context.cpp
    app_base_logger.h
    app_base_logger.cpp
    app_base_file_logger.h
    app_base_file_logger.cpp
    app_base_high_dpi_policy.h
    app_base_high_dpi_policy.cpp
    app_base_localization.h
    app_base_localization.cpp
    app_base_screen_profile.h
    app_base_screen_profile.cpp
    app_base_settings.h
    app_base_settings.cpp
    app_base_style.h
    app_base_style.cpp
    app_base_dialog_helper.h
    app_base_dialog_helper.cpp
    app_base_widget_metrics.h
    app_base_widget_metrics.cpp
)

add_library(qt_base STATIC ${BASE_SOURCES})
target_link_libraries(qt_base PUBLIC Qt${QT_VERSION_MAJOR}::Widgets spdlog::spdlog_header_only)
if(WIN32)
    target_link_libraries(qt_base PRIVATE dwmapi)
    target_compile_definitions(qt_base PUBLIC SPDLOG_WCHAR_FILENAMES)
endif()
target_compile_definitions(qt_base PUBLIC
    SPDLOG_ACTIVE_LEVEL=${APP_LOG_LEVEL_DEFINE}
    APP_LOG_LEVEL=${APP_LOG_LEVEL_DEFINE}
    APP_LOG_CONSOLE=${APP_LOG_CONSOLE_DEFINE}
    APP_LOG_OWN_CONSOLE=${APP_LOG_OWN_CONSOLE_DEFINE}
    APP_DISPLAY_NAME="${APP_DISPLAY_NAME}"
    APP_ORGANIZATION_NAME="${APP_ORGANIZATION_NAME}"
    APP_ORGANIZATION_DOMAIN="${APP_ORGANIZATION_DOMAIN}"
    APP_CONFIG_FILE_NAME="${APP_CONFIG_FILE_NAME}"
    APP_TRANSLATION_PREFIX="${APP_TRANSLATION_PREFIX}"
)
target_include_directories(qt_base PUBLIC "${CMAKE_SOURCE_DIR}")

