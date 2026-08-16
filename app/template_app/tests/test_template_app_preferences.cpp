#include <QtTest/QtTest>

#include "base/app_base_context.h"
#include "product/preferences/product_preferences.h"

#include <QSettings>

class TestProductPreferences final : public QObject {
    Q_OBJECT

private slots:
    void init();
    void defaultsToSevenDays();
    void persistsLogRetention();
};

void TestProductPreferences::init() {
    QSettings(AppBaseContext::configFilePath(), QSettings::IniFormat).clear();
}

void TestProductPreferences::defaultsToSevenDays() {
    QCOMPARE(ProductPreferences::logRetentionDays(), 7);
}

void TestProductPreferences::persistsLogRetention() {
    ProductPreferences::setLogRetentionDays(30);
    QCOMPARE(ProductPreferences::logRetentionDays(), 30);

    QSettings settings(AppBaseContext::configFilePath(), QSettings::IniFormat);
    settings.beginGroup(QStringLiteral("logging"));
    QCOMPARE(settings.value(QStringLiteral("retentionDays")).toInt(), 30);
}

QTEST_GUILESS_MAIN(TestProductPreferences)

#include "test_template_app_preferences.moc"
