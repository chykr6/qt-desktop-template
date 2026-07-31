#include "base/app_base_file_logger.h"
#include "base/app_base_logger.h"

#include <QtTest/QtTest>
#include <spdlog/spdlog.h>

class TestAppBaseLogger final : public QObject {
    Q_OBJECT

private slots:
    void exposesStableCategoryNames();
    void returnsCategoryLogger();
    void exposesConfiguredLevelName();
};

void TestAppBaseLogger::exposesStableCategoryNames() {
    QCOMPARE(AppBaseLogger::appCategory(), QStringLiteral("app"));
}

void TestAppBaseLogger::returnsCategoryLogger() {
    auto logger = AppBaseLogger::category(QStringLiteral("custom.test"));
    QVERIFY(logger);
    QCOMPARE(QString::fromStdString(logger->name()), QStringLiteral("custom.test"));
}

void TestAppBaseLogger::exposesConfiguredLevelName() {
    QVERIFY(!AppBaseFileLogger::currentLogLevelName().isEmpty());
}

QTEST_GUILESS_MAIN(TestAppBaseLogger)

#include "test_app_base_logger.moc"
