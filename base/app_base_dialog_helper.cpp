#include "app_base_dialog_helper.h"

void AppBaseDialogHelper::info(QWidget* parent, const QString& title, const QString& text) {
    QMessageBox::information(parent, title, text);
}

void AppBaseDialogHelper::warn(QWidget* parent, const QString& title, const QString& text) {
    QMessageBox::warning(parent, title, text);
}

void AppBaseDialogHelper::error(QWidget* parent, const QString& title, const QString& text) {
    QMessageBox::critical(parent, title, text);
}

bool AppBaseDialogHelper::confirm(QWidget* parent, const QString& title, const QString& text) {
    return QMessageBox::question(parent, title, text) == QMessageBox::Yes;
}
