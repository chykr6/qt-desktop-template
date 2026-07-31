#include "base/app_base_context.h"
#include "base/app_base_localization.h"

#include <QLocale>
#include <QSettings>
#include <QtTest/QtTest>

class TestAppBaseLocalization final : public QObject {
    Q_OBJECT

private slots:
    void currentLanguageDefaultsToSystemLocale();
    void currentLanguageResolvesSystemSettingToSystemLocale();
};

void TestAppBaseLocalization::currentLanguageDefaultsToSystemLocale() {
    QSettings(AppBaseContext::configFilePath(), QSettings::IniFormat).clear();

    QCOMPARE(AppBaseLocalization::currentLanguage(), QLocale::system().name());
}

void TestAppBaseLocalization::currentLanguageResolvesSystemSettingToSystemLocale() {
    AppBaseLocalization::setLanguage(QStringLiteral("system"));

    QCOMPARE(AppBaseLocalization::currentLanguage(), QLocale::system().name());
}

QTEST_GUILESS_MAIN(TestAppBaseLocalization)

#include "test_app_base_localization.moc"
