#ifndef APP_BASE_SETTINGS_H
#define APP_BASE_SETTINGS_H

#include <QMainWindow>
#include <QRect>
#include <QSize>
#include <QString>

class AppBaseSettings final {
public:
    AppBaseSettings();

    void restoreMainWindow(QMainWindow* window) const;
    void saveMainWindow(const QMainWindow* window) const;

    static QSize scaledSizeForDpi(const QSize& savedSize, double savedDpi, double currentDpi);
    static QRect scaledGeometryForDpi(const QRect& savedGeometry,
                                      const QRect& savedAvailableGeometry,
                                      const QRect& currentAvailableGeometry,
                                      double savedDpi,
                                      double currentDpi);

private:
};

#endif // APP_BASE_SETTINGS_H
