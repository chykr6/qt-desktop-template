#include <QtTest/QtTest>

#include "base/app_base_context.h"

class TestAppBaseContext : public QObject {
    Q_OBJECT

private slots:
    void configFilePathUsesConfiguredFileName();
    void appIdentityUsesConfiguredValues();
    void translationCandidatesNormalizeLocaleNames();
    void translationFileNameUsesConfiguredPrefix();
};

void TestAppBaseContext::configFilePathUsesConfiguredFileName() {
    const QString configFileName = QStringLiteral(APP_CONFIG_FILE_NAME);
    QVERIFY(AppBaseContext::configFilePath().endsWith(QStringLiteral("/") + configFileName) ||
            AppBaseContext::configFilePath().endsWith(QStringLiteral("\\") + configFileName));
}

void TestAppBaseContext::appIdentityUsesConfiguredValues() {
    QCOMPARE(AppBaseContext::displayName(), QStringLiteral(APP_DISPLAY_NAME));
    QCOMPARE(AppBaseContext::organizationName(), QStringLiteral(APP_ORGANIZATION_NAME));
    QCOMPARE(AppBaseContext::organizationDomain(), QStringLiteral(APP_ORGANIZATION_DOMAIN));
}

void TestAppBaseContext::translationCandidatesNormalizeLocaleNames() {
    const QStringList candidates = AppBaseContext::languageCandidates(QStringLiteral("zh_CN"));

    QCOMPARE(candidates.at(0), QStringLiteral("zh-CN"));
    QVERIFY(candidates.contains(QStringLiteral("zh_CN")));
    QVERIFY(candidates.contains(QStringLiteral("zh")));
}

void TestAppBaseContext::translationFileNameUsesConfiguredPrefix() {
    QCOMPARE(AppBaseContext::translationFileName(QStringLiteral("en")),
             QStringLiteral(APP_TRANSLATION_PREFIX) + QStringLiteral("_en.qm"));
}

QTEST_GUILESS_MAIN(TestAppBaseContext)
#include "test_app_base_context.moc"
