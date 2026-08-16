# Product-level option overrides for app/template_app.
#
# This file is included by the root CMakeLists.txt AFTER cmake/ProjectOptions.cmake,
# so plain set() here overrides the template defaults for this product only.
# New products generated from this template should replace these values.
#
# Note: APP_PRODUCT_DIR is resolved before this file is included; do not
# override it here.

set(APP_DISPLAY_NAME "Qt Desktop Template")
set(APP_ORGANIZATION_NAME "Example Organization")
set(APP_ORGANIZATION_DOMAIN "example.org")
set(APP_CONFIG_FILE_NAME "qt_desktop_template.ini")
set(APP_TRANSLATION_PREFIX "qt_desktop_template")
