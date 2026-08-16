#include "app_base_high_dpi_policy.h"

#include <QGuiApplication>

void AppBaseHighDpiPolicy::applyBeforeApplication() {
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QGuiApplication::setAttribute(Qt::AA_DisableWindowContextHelpButton);
#endif

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QGuiApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QGuiApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
#endif

    QGuiApplication::setHighDpiScaleFactorRoundingPolicy(scaleFactorRoundingPolicy());
}

Qt::HighDpiScaleFactorRoundingPolicy AppBaseHighDpiPolicy::scaleFactorRoundingPolicy() {
    return Qt::HighDpiScaleFactorRoundingPolicy::PassThrough;
}
