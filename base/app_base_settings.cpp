#include "app_base_settings.h"

#include "base/app_base_context.h"

#include <QGuiApplication>
#include <QScreen>
#include <QSettings>

namespace {
constexpr auto kUiGroup = "ui";

QSettings makeSettings() {
    return QSettings(AppBaseContext::configFilePath(), QSettings::IniFormat);
}

QScreen* screenByName(const QString& screenName) {
    if (screenName.isEmpty()) {
        return nullptr;
    }

    const QList<QScreen*> screens = QGuiApplication::screens();
    for (QScreen* screen : screens) {
        if (screen && screen->name() == screenName) {
            return screen;
        }
    }
    return nullptr;
}

QScreen* screenContaining(const QPoint& point) {
    const QList<QScreen*> screens = QGuiApplication::screens();
    for (QScreen* screen : screens) {
        if (screen && screen->availableGeometry().contains(point)) {
            return screen;
        }
    }
    return nullptr;
}

int scaledOffset(int savedOffset, int savedSpan, int savedSize, int currentSpan, int currentSize) {
    const int savedRange = qMax(0, savedSpan - savedSize);
    const int currentRange = qMax(0, currentSpan - currentSize);
    if (savedRange <= 0 || currentRange <= 0) {
        return 0;
    }

    const double ratio = static_cast<double>(savedOffset) / static_cast<double>(savedRange);
    return qBound(0, qRound(ratio * currentRange), currentRange);
}
} // namespace

AppBaseSettings::AppBaseSettings() {}

void AppBaseSettings::restoreMainWindow(QMainWindow* window) const {
    if (!window) {
        return;
    }

    QSettings settings = makeSettings();
    settings.beginGroup(QString::fromLatin1(kUiGroup));

    const QByteArray geometry = settings.value(QStringLiteral("geometry")).toByteArray();
    const QRect savedGeometry = settings.value(QStringLiteral("windowGeometry"), QRect()).toRect();
    const QRect savedAvailableGeometry = settings.value(QStringLiteral("screenAvailableGeometry"), QRect()).toRect();
    const double savedDpi = settings.value(QStringLiteral("logicalDpi"), 0.0).toDouble();
    QScreen* screen = screenByName(settings.value(QStringLiteral("screenName")).toString());
    if (!screen && savedGeometry.isValid()) {
        screen = screenContaining(savedGeometry.center());
    }
    if (!screen) {
        screen = window->screen() ? window->screen() : QGuiApplication::primaryScreen();
    }
    const double currentDpi = screen ? screen->logicalDotsPerInch() : savedDpi;

    if (!geometry.isEmpty() && qAbs(savedDpi - currentDpi) < 1.0) {
        window->restoreGeometry(geometry);
    } else {
        const QRect currentAvailableGeometry = screen ? screen->availableGeometry() : QRect();
        const QRect targetGeometry =
            scaledGeometryForDpi(savedGeometry, savedAvailableGeometry, currentAvailableGeometry, savedDpi, currentDpi);
        if (targetGeometry.isValid()) {
            window->setGeometry(targetGeometry);
        } else if (screen) {
            const QSize savedSize = settings.value(QStringLiteral("size"), window->size()).toSize();
            window->resize(scaledSizeForDpi(savedSize, savedDpi, currentDpi));
            window->move(screen->availableGeometry().center() - window->rect().center());
        }
    }

    const QByteArray state = settings.value(QStringLiteral("state")).toByteArray();
    if (!state.isEmpty()) {
        window->restoreState(state);
    }
}

void AppBaseSettings::saveMainWindow(const QMainWindow* window) const {
    if (!window) {
        return;
    }

    QSettings settings = makeSettings();
    settings.beginGroup(QString::fromLatin1(kUiGroup));
    settings.setValue(QStringLiteral("geometry"), window->saveGeometry());
    settings.setValue(QStringLiteral("state"), window->saveState());
    settings.setValue(QStringLiteral("size"), window->size());
    QScreen* screen = window->screen();
    settings.setValue(QStringLiteral("windowGeometry"),
                      window->normalGeometry().isValid() ? window->normalGeometry() : window->geometry());
    settings.setValue(QStringLiteral("screenName"), screen ? screen->name() : QString());
    settings.setValue(QStringLiteral("screenAvailableGeometry"), screen ? screen->availableGeometry() : QRect());
    settings.setValue(QStringLiteral("logicalDpi"), screen ? screen->logicalDotsPerInch() : 0.0);
}

QSize AppBaseSettings::scaledSizeForDpi(const QSize& savedSize, double savedDpi, double currentDpi) {
    if (!savedSize.isValid() || savedDpi <= 0.0 || currentDpi <= 0.0) {
        return savedSize;
    }

    const double scale = currentDpi / savedDpi;
    return QSize(qRound(savedSize.width() * scale), qRound(savedSize.height() * scale));
}

QRect AppBaseSettings::scaledGeometryForDpi(const QRect& savedGeometry,
                                            const QRect& savedAvailableGeometry,
                                            const QRect& currentAvailableGeometry,
                                            double savedDpi,
                                            double currentDpi) {
    if (!savedGeometry.isValid() || !savedAvailableGeometry.isValid() || !currentAvailableGeometry.isValid()) {
        return savedGeometry;
    }

    const QSize scaledSize = scaledSizeForDpi(savedGeometry.size(), savedDpi, currentDpi);
    if (!scaledSize.isValid()) {
        return savedGeometry;
    }

    const QSize boundedSize(qMin(scaledSize.width(), currentAvailableGeometry.width()),
                            qMin(scaledSize.height(), currentAvailableGeometry.height()));
    const int savedX = savedGeometry.x() - savedAvailableGeometry.x();
    const int savedY = savedGeometry.y() - savedAvailableGeometry.y();
    const int x = currentAvailableGeometry.x() + scaledOffset(savedX,
                                                              savedAvailableGeometry.width(),
                                                              savedGeometry.width(),
                                                              currentAvailableGeometry.width(),
                                                              boundedSize.width());
    const int y = currentAvailableGeometry.y() + scaledOffset(savedY,
                                                              savedAvailableGeometry.height(),
                                                              savedGeometry.height(),
                                                              currentAvailableGeometry.height(),
                                                              boundedSize.height());
    return QRect(QPoint(x, y), boundedSize);
}
