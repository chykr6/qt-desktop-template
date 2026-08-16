#include <QtTest/QtTest>

#include "base/app_base_high_dpi_policy.h"

class TestHighDpiPolicy final : public QObject {
    Q_OBJECT

private slots:
    void usesPassThroughRoundingPolicy();
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    void applyBeforeApplicationDisablesDialogContextHelpButton();
#endif
};

void TestHighDpiPolicy::usesPassThroughRoundingPolicy() {
    QCOMPARE(AppBaseHighDpiPolicy::scaleFactorRoundingPolicy(), Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
}

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
void TestHighDpiPolicy::applyBeforeApplicationDisablesDialogContextHelpButton() {
    AppBaseHighDpiPolicy::applyBeforeApplication();

    QVERIFY(QCoreApplication::testAttribute(Qt::AA_DisableWindowContextHelpButton));
}
#endif

QTEST_GUILESS_MAIN(TestHighDpiPolicy)

#include "test_app_base_high_dpi_policy.moc"
