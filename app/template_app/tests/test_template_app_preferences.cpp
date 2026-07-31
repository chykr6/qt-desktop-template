#include "product/preferences/product_preferences.h"

#include <QCoreApplication>
#include <QTemporaryDir>
#include <QtTest>

class TestTemplateAppPreferences final : public QObject {
    Q_OBJECT

private slots:
    void welcomeTextRoundTrips() {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        Q_UNUSED(directory);
        ProductPreferences::setWelcomeText(QStringLiteral("test value"));
        QCOMPARE(ProductPreferences::welcomeText(), QStringLiteral("test value"));
    }
};

QTEST_MAIN(TestTemplateAppPreferences)
#include "test_template_app_preferences.moc"
