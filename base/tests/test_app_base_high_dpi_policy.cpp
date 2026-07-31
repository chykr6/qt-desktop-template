#include <QtTest/QtTest>

#include "base/app_base_high_dpi_policy.h"

class TestHighDpiPolicy final : public QObject {
    Q_OBJECT

private slots:
    void usesPassThroughRoundingPolicy();
    void applyBeforeApplicationDisablesDialogContextHelpButton();
};

void TestHighDpiPolicy::usesPassThroughRoundingPolicy() {
    QCOMPARE(AppBaseHighDpiPolicy::scaleFactorRoundingPolicy(), Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
}

void TestHighDpiPolicy::applyBeforeApplicationDisablesDialogContextHelpButton() {
    AppBaseHighDpiPolicy::applyBeforeApplication();

    QVERIFY(QCoreApplication::testAttribute(Qt::AA_DisableWindowContextHelpButton));
}

QTEST_GUILESS_MAIN(TestHighDpiPolicy)

#include "test_app_base_high_dpi_policy.moc"
