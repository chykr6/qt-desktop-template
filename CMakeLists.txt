cmake_minimum_required(VERSION 3.24)
project(qt_desktop_template VERSION 0.2.0 LANGUAGES CXX)

include(GNUInstallDirs)
include(CTest)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(ProjectOptions)
include(TestHelpers)

if(NOT CMAKE_CONFIGURATION_TYPES)
    if(NOT CMAKE_BUILD_TYPE)
        set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type for single-configuration generators" FORCE)
    endif()
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release RelWithDebInfo MinSizeRel)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_LIBDIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_LIBDIR}")
foreach(config IN ITEMS Debug Release RelWithDebInfo MinSizeRel)
    string(TOUPPER "${config}" config_upper)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${config_upper} "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${config_upper} "${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}")
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${config_upper} "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}")
endforeach()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Widgets Test)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Widgets Test)

if(NOT EXISTS "${APP_PRODUCT_SOURCE_DIR}/CMakeLists.txt")
    message(FATAL_ERROR "APP_PRODUCT_DIR must point to an application directory with CMakeLists.txt: ${APP_PRODUCT_SOURCE_DIR}")
endif()

if(EXISTS "${APP_PRODUCT_SOURCE_DIR}/ProductOptions.cmake")
    include("${APP_PRODUCT_SOURCE_DIR}/ProductOptions.cmake")
endif()
qt_template_finalize_project_options()

if(WIN32 AND EXISTS "${APP_PRODUCT_ICON_RC}")
    set(APP_RC_TWEAK "${PROJECT_VERSION_TWEAK}")
    if(NOT APP_RC_TWEAK)
        set(APP_RC_TWEAK 0)
    endif()
    set(APP_RC_VERSION "${PROJECT_VERSION_MAJOR},${PROJECT_VERSION_MINOR},${PROJECT_VERSION_PATCH},${APP_RC_TWEAK}")
    set(APP_RC_COPYRIGHT "Copyright (c) ${APP_ORGANIZATION_NAME}")
    configure_file("${APP_PRODUCT_ICON_RC}" "${CMAKE_CURRENT_BINARY_DIR}/app_icon.rc" @ONLY)
    set(APP_WINDOWS_RESOURCES "${CMAKE_CURRENT_BINARY_DIR}/app_icon.rc")
endif()

add_subdirectory(third_party)
add_subdirectory(base)
add_subdirectory("${APP_PRODUCT_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/app_product")

if(BUILD_TESTING)
    set(QT_TEMPLATE_TEST_PATH_ENV "PATH=$<TARGET_FILE_DIR:Qt${QT_VERSION_MAJOR}::Core>;$ENV{PATH}")
    add_subdirectory(base/tests EXCLUDE_FROM_ALL)
    if(EXISTS "${APP_PRODUCT_SOURCE_DIR}/tests/CMakeLists.txt")
        add_subdirectory("${APP_PRODUCT_SOURCE_DIR}/tests" "${CMAKE_BINARY_DIR}/app_product_tests" EXCLUDE_FROM_ALL)
    endif()
    get_property(QT_TEMPLATE_TEST_TARGETS GLOBAL PROPERTY QT_TEMPLATE_TEST_TARGETS)
    get_property(QT_TEMPLATE_BASE_TEST_TARGETS GLOBAL PROPERTY QT_TEMPLATE_BASE_TEST_TARGETS)
    get_property(QT_TEMPLATE_APP_TEST_TARGETS GLOBAL PROPERTY QT_TEMPLATE_APP_TEST_TARGETS)

    add_custom_target(check
        COMMAND "${CMAKE_CTEST_COMMAND}" --output-on-failure
        DEPENDS ${QT_TEMPLATE_TEST_TARGETS}
        WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
        USES_TERMINAL
    )
    add_custom_target(check_base
        COMMAND "${CMAKE_CTEST_COMMAND}" --output-on-failure -L base
        DEPENDS ${QT_TEMPLATE_BASE_TEST_TARGETS}
        WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
        USES_TERMINAL
    )
    add_custom_target(check_app
        COMMAND "${CMAKE_CTEST_COMMAND}" --output-on-failure -L app
        DEPENDS ${QT_TEMPLATE_APP_TEST_TARGETS}
        WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
        USES_TERMINAL
    )
endif()
