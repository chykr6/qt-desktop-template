#ifndef APP_BASE_STYLE_H
#define APP_BASE_STYLE_H

#include <QApplication>
#include <QString>

class AppBaseStyle final {
public:
    static void apply(QApplication& app, const QString& qssPath);
    static void refreshNativeTitleBars(QApplication& app);
    static QString currentTheme();
    static void setTheme(const QString& theme);
};

#endif // APP_BASE_STYLE_H
