#include "product_preferences.h"

#include "base/app_base_context.h"

#include <QSettings>

namespace {
QSettings settings() {
    return QSettings(AppBaseContext::configFilePath(), QSettings::IniFormat);
}
} // namespace

int ProductPreferences::logRetentionDays() {
    return settings().value(QStringLiteral("logging/retentionDays"), 7).toInt();
}

void ProductPreferences::setLogRetentionDays(int days) {
    QSettings appSettings = settings();
    appSettings.setValue(QStringLiteral("logging/retentionDays"), days);
}
