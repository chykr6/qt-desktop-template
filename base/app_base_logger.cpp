#include "app_base_logger.h"

#include <spdlog/spdlog.h>

std::shared_ptr<spdlog::logger> AppBaseLogger::category(const QString& name) {
    auto logger = spdlog::get(name.toStdString());
    if (logger) {
        return logger;
    }

    auto defaultLogger = spdlog::default_logger();
    if (!defaultLogger) {
        return spdlog::default_logger();
    }

    auto child = defaultLogger->clone(name.toStdString());
    spdlog::register_logger(child);
    return child;
}

QString AppBaseLogger::appCategory() {
    return QStringLiteral("app");
}
