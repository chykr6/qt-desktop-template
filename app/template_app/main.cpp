#include "app_shell/main_window.h"

#include "base/app_base_context.h"
#include "base/app_base_file_logger.h"
#include "base/app_base_high_dpi_policy.h"
#include "base/app_base_localization.h"
#include "base/app_base_logger.h"
#include "product/preferences/product_preferences.h"

#include <QApplication>
#include <QFile>
#include <QFont>
#include <QIcon>
#include <QTextStream>

#include <spdlog/spdlog.h>

namespace {
QFont applicationFont() {
#ifdef Q_OS_WIN
    return QFont(QStringLiteral("Microsoft YaHei UI"), 9);
#else
    return QFont(QStringLiteral("Segoe UI"), 9);
#endif
}

void applyApplicationStyle(QApplication& app) {
    QFile file(QStringLiteral(":/style.qss"));
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }
    QTextStream in(&file);
    app.setStyleSheet(in.readAll());
}
} // namespace

int main(int argc, char* argv[]) {
    AppBaseHighDpiPolicy::applyBeforeApplication();
    QApplication app(argc, argv);
    QApplication::setApplicationName(AppBaseContext::displayName());
    QApplication::setApplicationVersion(QStringLiteral(APP_VERSION));
    QApplication::setOrganizationName(AppBaseContext::organizationName());
    QApplication::setOrganizationDomain(AppBaseContext::organizationDomain());
    QApplication::setFont(applicationFont());
    QApplication::setWindowIcon(QIcon(QStringLiteral(":/icons/template_app.svg")));

    AppBaseFileLogger::install(ProductPreferences::logRetentionDays());
    AppBaseLocalization::installTranslator(app);
    applyApplicationStyle(app);

    auto logger = AppBaseLogger::category(AppBaseLogger::appCategory());
    if (logger) {
        logger->info("startup app={} version={} qt={} logFile={} logLevel={} logConsole={}",
                     AppBaseContext::displayName().toStdString(),
                     QStringLiteral(APP_VERSION).toStdString(),
                     QString::fromLatin1(qVersion()).toStdString(),
                     AppBaseFileLogger::currentLogFilePath().toStdString(),
                     AppBaseFileLogger::currentLogLevelName().toStdString(),
                     AppBaseFileLogger::isConsoleEnabled());
    }

    MainWindow window;
    window.show();
    return app.exec();
}
