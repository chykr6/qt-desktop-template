#include "base/app_base_widget_metrics.h"

#include <QComboBox>
#include <QSpinBox>
#include <QtTest/QtTest>

class TestWidgetSizeHelper : public QObject {
    Q_OBJECT

private slots:
    void spinBoxWidthFitsFourDigits();
    void comboBoxWidthFitsLongestText();
};

void TestWidgetSizeHelper::spinBoxWidthFitsFourDigits() {
    QSpinBox spin;
    spin.setRange(1, 9999);

    const int width = AppBaseWidgetMetrics::spinBoxWidthForText(&spin, QStringLiteral("9999"));

    QVERIFY(width >= spin.sizeHint().width());
    QVERIFY(width > spin.fontMetrics().horizontalAdvance(QStringLiteral("9999")));
}

void TestWidgetSizeHelper::comboBoxWidthFitsLongestText() {
    QComboBox combo;
    combo.addItem(QStringLiteral("ms"));
    combo.addItem(QStringLiteral("s"));
    combo.addItem(QStringLiteral("min"));

    const int width = AppBaseWidgetMetrics::comboBoxWidthForText(&combo, QStringLiteral("min"));

    QVERIFY(width >= combo.sizeHint().width());
    QVERIFY(width > combo.fontMetrics().horizontalAdvance(QStringLiteral("min")));
}

QTEST_MAIN(TestWidgetSizeHelper)

#include "test_app_base_widget_metrics.moc"
