#include <QtTest/QtTest>

#include "base/app_base_screen_profile.h"

class TestScreenLayoutProfile final : public QObject {
    Q_OBJECT

private slots:
    void classifiesSmallLaptopLogicalSizeAsCompact();
    void classifiesVerySmallAvailableSizeAsTiny();
    void classifiesDesktopSizeAsRegular();
    void classifiesHighDpiLaptopAsCompact();
    void clampsPreferredSizeToAvailableGeometry();
};

void TestScreenLayoutProfile::classifiesSmallLaptopLogicalSizeAsCompact() {
    const AppBaseScreenProfile profile = AppBaseScreenProfile::fromAvailableSize(QSize(1093, 614));

    QCOMPARE(profile.sizeClass(), AppBaseScreenProfile::SizeClass::Compact);
    QVERIFY(profile.isCompactOrSmaller());
}

void TestScreenLayoutProfile::classifiesVerySmallAvailableSizeAsTiny() {
    const AppBaseScreenProfile profile = AppBaseScreenProfile::fromAvailableSize(QSize(960, 560));

    QCOMPARE(profile.sizeClass(), AppBaseScreenProfile::SizeClass::Tiny);
    QVERIFY(profile.isCompactOrSmaller());
}

void TestScreenLayoutProfile::classifiesDesktopSizeAsRegular() {
    const AppBaseScreenProfile profile = AppBaseScreenProfile::fromAvailableSize(QSize(1920, 1040));

    QCOMPARE(profile.sizeClass(), AppBaseScreenProfile::SizeClass::Regular);
    QVERIFY(!profile.isCompactOrSmaller());
}

void TestScreenLayoutProfile::classifiesHighDpiLaptopAsCompact() {
    const AppBaseScreenProfile profile = AppBaseScreenProfile::fromScreenMetrics(QSize(1707, 960), 1.5);

    QCOMPARE(profile.sizeClass(), AppBaseScreenProfile::SizeClass::Compact);
    QVERIFY(profile.isCompactOrSmaller());
}

void TestScreenLayoutProfile::clampsPreferredSizeToAvailableGeometry() {
    const QSize clamped = AppBaseScreenProfile::clampedWindowSize(QSize(1180, 760), QSize(1093, 614), QSize(900, 560));

    QCOMPARE(clamped, QSize(1093, 614));
}

QTEST_GUILESS_MAIN(TestScreenLayoutProfile)

#include "test_app_base_screen_profile.moc"
