#ifndef APP_BASE_DIALOG_HELPER_H
#define APP_BASE_DIALOG_HELPER_H

#include <QMessageBox>
#include <QString>
#include <QWidget>

class AppBaseDialogHelper final {
public:
    static void info(QWidget* parent, const QString& title, const QString& text);
    static void warn(QWidget* parent, const QString& title, const QString& text);
    static void error(QWidget* parent, const QString& title, const QString& text);
    static bool confirm(QWidget* parent, const QString& title, const QString& text);
};

#endif // APP_BASE_DIALOG_HELPER_H
