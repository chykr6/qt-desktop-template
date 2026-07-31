#include "app_shell/main_window.h"

#include "base/app_base_context.h"
#include "base/app_base_file_logger.h"
#include "base/app_base_high_dpi_policy.h"
#include "base/app_base_localization.h"
#include "base/app_base_logger.h"
#include "base/app_base_style.h"
#include "product/preferences/product_preferences.h"

#include <QApplication>
#include <QFont>
#include <QIcon>

#include <spdlog/spdlog.h>

namespace {
QFont applicationFont() {
#ifdef Q_OS_WIN
    return QFont(QStringLiteral("Microsoft YaHei UI"), 9);
#else
    return QFont(QStringLiteral("Segoe UI"), 9);
#endif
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

    AppBaseFileLogger::install(ProductPreferences::logRetentionDays());
    AppBaseLocalization::installTranslator(app);
    AppBaseStyle::apply(app, QStringLiteral(":/style.qss"));

    auto logger = AppBaseLogger::category(AppBaseLogger::appCategory());
    if (logger) {
        logger->info("startup app={} version={} qt={}",
                     AppBaseContext::displayName().toStdString(),
                     QStringLiteral(APP_VERSION).toStdString(),
                     QString::fromLatin1(qVersion()).toStdString());
    }

    MainWindow window;
    window.show();
    return app.exec();
}
