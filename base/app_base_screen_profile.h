#ifndef APP_BASE_SCREEN_PROFILE_H
#define APP_BASE_SCREEN_PROFILE_H

#include <QSize>

class QScreen;
class QWidget;

class AppBaseScreenProfile final {
public:
    enum class SizeClass {
        Tiny,
        Compact,
        Regular
    };

    static AppBaseScreenProfile fromAvailableSize(const QSize& availableSize);
    static AppBaseScreenProfile fromScreenMetrics(const QSize& availableSize, qreal devicePixelRatio);
    static AppBaseScreenProfile fromScreen(const QScreen* screen);
    static AppBaseScreenProfile fromWidget(const QWidget* widget);
    static AppBaseScreenProfile current();
    static QSize clampedWindowSize(const QSize& preferredSize, const QSize& availableSize, const QSize& minimumSize);

    QSize availableSize() const;
    SizeClass sizeClass() const;
    bool isCompactOrSmaller() const;
    bool isTiny() const;

private:
    explicit AppBaseScreenProfile(const QSize& availableSize);
    AppBaseScreenProfile(const QSize& availableSize, qreal devicePixelRatio);

    QSize m_availableSize;
    qreal m_devicePixelRatio = 1.0;
    SizeClass m_sizeClass = SizeClass::Regular;
};

#endif // APP_BASE_SCREEN_PROFILE_H
