#include <QtTest/QtTest>

#include "base/app_base_context.h"
#include "base/app_base_settings.h"

#include <QSettings>

class TestSettingsManager final : public QObject {
    Q_OBJECT

private slots:
    void init();
    void scalesSizeWhenDpiChanges();
    void scalesGeometryAcrossScreensWhenDpiChanges();
    void keepsSizeWhenSavedDpiIsInvalid();
    void usesAppConfigFileForGenericSettings();
};

void TestSettingsManager::init() {
    QSettings(AppBaseContext::configFilePath(), QSettings::IniFormat).clear();
}

void TestSettingsManager::scalesSizeWhenDpiChanges() {
    QCOMPARE(AppBaseSettings::scaledSizeForDpi(QSize(800, 600), 192.0, 96.0), QSize(400, 300));
}

void TestSettingsManager::scalesGeometryAcrossScreensWhenDpiChanges() {
    const QRect savedGeometry(2200, 120, 1200, 800);
    const QRect savedScreen(1920, 0, 2560, 1440);
    const QRect currentScreen(0, 0, 2560, 1600);

    const QRect restored =
        AppBaseSettings::scaledGeometryForDpi(savedGeometry, savedScreen, currentScreen, 192.0, 144.0);

    QCOMPARE(restored.size(), QSize(900, 600));
    QVERIFY(currentScreen.contains(restored));
    QVERIFY(restored.x() > currentScreen.x());
}

void TestSettingsManager::keepsSizeWhenSavedDpiIsInvalid() {
    QCOMPARE(AppBaseSettings::scaledSizeForDpi(QSize(800, 600), 0.0, 96.0), QSize(800, 600));
}

void TestSettingsManager::usesAppConfigFileForGenericSettings() {
    QSettings settings(AppBaseContext::configFilePath(), QSettings::IniFormat);
    settings.beginGroup(QStringLiteral("generic"));
    settings.setValue(QStringLiteral("flag"), true);
    settings.endGroup();

    QSettings reloaded(AppBaseContext::configFilePath(), QSettings::IniFormat);
    reloaded.beginGroup(QStringLiteral("generic"));
    QVERIFY(reloaded.value(QStringLiteral("flag"), false).toBool());
}

QTEST_GUILESS_MAIN(TestSettingsManager)

#include "test_app_base_settings.moc"
