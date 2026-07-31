#include "app_base_screen_profile.h"

#include <QGuiApplication>
#include <QScreen>
#include <QWidget>
#include <QWindow>

namespace {
constexpr qreal kCompactScaleFactor = 1.25;
constexpr qreal kHighScaleFactor = 1.5;

AppBaseScreenProfile::SizeClass classifySize(const QSize& availableSize, qreal devicePixelRatio) {
    if (!availableSize.isValid()) {
        return AppBaseScreenProfile::SizeClass::Regular;
    }
    if (availableSize.width() <= 1000 || availableSize.height() <= 580) {
        return AppBaseScreenProfile::SizeClass::Tiny;
    }
    if (availableSize.width() <= 1200 || availableSize.height() <= 700) {
        return AppBaseScreenProfile::SizeClass::Compact;
    }
    if (devicePixelRatio >= kHighScaleFactor && (availableSize.width() <= 1800 || availableSize.height() <= 1100)) {
        return AppBaseScreenProfile::SizeClass::Compact;
    }
    if (devicePixelRatio >= kCompactScaleFactor && (availableSize.width() <= 1500 || availableSize.height() <= 850)) {
        return AppBaseScreenProfile::SizeClass::Compact;
    }
    return AppBaseScreenProfile::SizeClass::Regular;
}

const QScreen* screenForWidget(const QWidget* widget) {
    if (!widget) {
        return QGuiApplication::primaryScreen();
    }

    if (const QWindow* handle = widget->windowHandle()) {
        if (handle->screen()) {
            return handle->screen();
        }
    }

    if (const QWidget* windowWidget = widget->window()) {
        if (const QWindow* handle = windowWidget->windowHandle()) {
            if (handle->screen()) {
                return handle->screen();
            }
        }
        if (windowWidget->isVisible()) {
            const QPoint center = windowWidget->mapToGlobal(windowWidget->rect().center());
            if (const QScreen* screen = QGuiApplication::screenAt(center)) {
                return screen;
            }
        }
    }

    return QGuiApplication::primaryScreen();
}
} // namespace

AppBaseScreenProfile AppBaseScreenProfile::fromAvailableSize(const QSize& availableSize) {
    return AppBaseScreenProfile(availableSize);
}

AppBaseScreenProfile AppBaseScreenProfile::fromScreenMetrics(const QSize& availableSize, qreal devicePixelRatio) {
    return AppBaseScreenProfile(availableSize, devicePixelRatio);
}

AppBaseScreenProfile AppBaseScreenProfile::fromScreen(const QScreen* screen) {
    return screen ? fromScreenMetrics(screen->availableGeometry().size(), screen->devicePixelRatio())
                  : fromAvailableSize(QSize());
}

AppBaseScreenProfile AppBaseScreenProfile::fromWidget(const QWidget* widget) {
    return fromScreen(screenForWidget(widget));
}

AppBaseScreenProfile AppBaseScreenProfile::current() {
    return fromScreen(QGuiApplication::primaryScreen());
}

QSize AppBaseScreenProfile::clampedWindowSize(const QSize& preferredSize,
                                              const QSize& availableSize,
                                              const QSize& minimumSize) {
    if (!preferredSize.isValid() || !availableSize.isValid()) {
        return preferredSize;
    }

    const QSize bounded(qMin(preferredSize.width(), availableSize.width()),
                        qMin(preferredSize.height(), availableSize.height()));
    return QSize(qMax(minimumSize.width(), bounded.width()), qMax(minimumSize.height(), bounded.height()));
}

QSize AppBaseScreenProfile::availableSize() const {
    return m_availableSize;
}

AppBaseScreenProfile::SizeClass AppBaseScreenProfile::sizeClass() const {
    return m_sizeClass;
}

bool AppBaseScreenProfile::isCompactOrSmaller() const {
    return m_sizeClass == SizeClass::Compact || m_sizeClass == SizeClass::Tiny;
}

bool AppBaseScreenProfile::isTiny() const {
    return m_sizeClass == SizeClass::Tiny;
}

AppBaseScreenProfile::AppBaseScreenProfile(const QSize& availableSize) : AppBaseScreenProfile(availableSize, 1.0) {}

AppBaseScreenProfile::AppBaseScreenProfile(const QSize& availableSize, qreal devicePixelRatio)
    : m_availableSize(availableSize), m_devicePixelRatio(qMax<qreal>(1.0, devicePixelRatio)),
      m_sizeClass(classifySize(availableSize, m_devicePixelRatio)) {}
