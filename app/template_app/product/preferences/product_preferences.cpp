#include "product_preferences.h"

#include "base/app_base_context.h"

#include <QSettings>

namespace {
QSettings settings() {
    return QSettings(AppBaseContext::configFilePath(), QSettings::IniFormat);
}
} // namespace

QString ProductPreferences::welcomeText() {
    return settings()
        .value(QStringLiteral("app/welcomeText"), QStringLiteral("Welcome to Qt Desktop Template"))
        .toString();
}

void ProductPreferences::setWelcomeText(const QString& text) {
    QSettings appSettings = settings();
    appSettings.setValue(QStringLiteral("app/welcomeText"), text);
}

int ProductPreferences::logRetentionDays() {
    return settings().value(QStringLiteral("logging/retentionDays"), 7).toInt();
}
