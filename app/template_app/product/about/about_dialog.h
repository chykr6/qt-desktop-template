#ifndef TEMPLATE_APP_ABOUT_DIALOG_H
#define TEMPLATE_APP_ABOUT_DIALOG_H

#include <QDialog>

class AboutDialog final : public QDialog {
    Q_OBJECT

public:
    explicit AboutDialog(QWidget* parent = nullptr);
};

#endif // TEMPLATE_APP_ABOUT_DIALOG_H
