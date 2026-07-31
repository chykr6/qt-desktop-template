#ifndef APP_BASE_LOGGER_H
#define APP_BASE_LOGGER_H

#include <QString>

#include <memory>

namespace spdlog {
class logger;
}

class AppBaseLogger final {
public:
    static std::shared_ptr<spdlog::logger> category(const QString& name);
    static QString appCategory();
};

#endif // APP_BASE_LOGGER_H
