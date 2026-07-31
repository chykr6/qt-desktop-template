set(TEMPLATE_APP_SOURCES
    app_shell/main_window.h
    app_shell/main_window.cpp
    product/about/about_dialog.h
    product/about/about_dialog.cpp
    product/preferences/preferences_dialog.h
    product/preferences/preferences_dialog.cpp
    product/preferences/product_preferences.h
    product/preferences/product_preferences.cpp
    product/logging/product_log_workflow.h
    product/logging/product_log_workflow.cpp
    product/release_notes/release_notes_dialog.h
    product/release_notes/release_notes_dialog.cpp
    resources/resources.qrc
)

add_library(template_app_product OBJECT ${TEMPLATE_APP_SOURCES})
target_link_libraries(template_app_product PUBLIC qt_base Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Svg)
target_include_directories(template_app_product PUBLIC "${CMAKE_SOURCE_DIR}" "${CMAKE_SOURCE_DIR}/app" "${CMAKE_CURRENT_SOURCE_DIR}")
string(TIMESTAMP TEMPLATE_APP_BUILD_DATE "%Y-%m-%d")
target_compile_definitions(template_app_product PRIVATE APP_BUILD_DATE="${TEMPLATE_APP_BUILD_DATE}")

set(TEMPLATE_APP_EXECUTABLE_OPTIONS)
if(WIN32 AND (NOT APP_LOG_CONSOLE OR APP_LOG_OWN_CONSOLE))
    list(APPEND TEMPLATE_APP_EXECUTABLE_OPTIONS WIN32)
endif()
if(APPLE)
    list(APPEND TEMPLATE_APP_EXECUTABLE_OPTIONS MACOSX_BUNDLE)
endif()

if(QT_VERSION_MAJOR EQUAL 6)
    qt_add_executable(${PROJECT_NAME} ${TEMPLATE_APP_EXECUTABLE_OPTIONS} main.cpp)
else()
    add_executable(${PROJECT_NAME} ${TEMPLATE_APP_EXECUTABLE_OPTIONS} main.cpp)
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE template_app_product)
target_compile_definitions(${PROJECT_NAME} PRIVATE APP_VERSION="${PROJECT_VERSION}")
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_SOURCE_DIR}" "${CMAKE_SOURCE_DIR}/app" "${CMAKE_CURRENT_SOURCE_DIR}")

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION "." BUNDLE DESTINATION ".")

if(APPLE)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE_BUNDLE_NAME "${APP_DISPLAY_NAME}"
        MACOSX_BUNDLE_GUI_IDENTIFIER "${APP_ORGANIZATION_DOMAIN}.${PROJECT_NAME}"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
    )
endif()
