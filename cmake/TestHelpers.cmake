function(qt_template_add_qt_test target)
    cmake_parse_arguments(QT_TEMPLATE_TEST "UI" "SUITE" "SOURCES;LIBRARIES" ${ARGN})

    if(QT_VERSION_MAJOR EQUAL 6)
        qt_add_executable(${target} ${QT_TEMPLATE_TEST_SOURCES})
    else()
        add_executable(${target} ${QT_TEMPLATE_TEST_SOURCES})
    endif()
    target_link_libraries(${target} PRIVATE ${QT_TEMPLATE_TEST_LIBRARIES} Qt${QT_VERSION_MAJOR}::Test)
    if(TARGET nlohmann_json::nlohmann_json)
        target_link_libraries(${target} PRIVATE nlohmann_json::nlohmann_json)
    endif()
    target_include_directories(${target} PRIVATE "${CMAKE_SOURCE_DIR}" "${CMAKE_SOURCE_DIR}/app")
    if(DEFINED APP_PRODUCT_SOURCE_DIR)
        target_include_directories(${target} PRIVATE "${APP_PRODUCT_SOURCE_DIR}")
    endif()

    target_compile_definitions(${target} PRIVATE QT_TEMPLATE_SOURCE_DIR="${CMAKE_SOURCE_DIR}")

    if(NOT QT_TEMPLATE_TEST_SUITE)
        set(QT_TEMPLATE_TEST_SUITE "app")
    endif()
    string(TOLOWER "${QT_TEMPLATE_TEST_SUITE}" QT_TEMPLATE_TEST_SUITE)
    if(NOT QT_TEMPLATE_TEST_SUITE STREQUAL "base" AND NOT QT_TEMPLATE_TEST_SUITE STREQUAL "app")
        message(FATAL_ERROR "qt_template_add_qt_test SUITE must be base or app: ${QT_TEMPLATE_TEST_SUITE}")
    endif()

    if(QT_TEMPLATE_TEST_UI)
        set(QT_TEMPLATE_TEST_KIND "ui")
    else()
        set(QT_TEMPLATE_TEST_KIND "non_ui")
    endif()

    add_test(NAME ${target} COMMAND ${target})
    set_tests_properties(${target} PROPERTIES
        ENVIRONMENT "${QT_TEMPLATE_TEST_PATH_ENV}"
        LABELS "${QT_TEMPLATE_TEST_SUITE};${QT_TEMPLATE_TEST_KIND}"
    )

    set_property(GLOBAL APPEND PROPERTY QT_TEMPLATE_TEST_TARGETS ${target})
    if(QT_TEMPLATE_TEST_SUITE STREQUAL "base")
        set_property(GLOBAL APPEND PROPERTY QT_TEMPLATE_BASE_TEST_TARGETS ${target})
    else()
        set_property(GLOBAL APPEND PROPERTY QT_TEMPLATE_APP_TEST_TARGETS ${target})
    endif()
endfunction()
