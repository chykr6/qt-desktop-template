#ifndef TEMPLATE_APP_PREFERENCES_DIALOG_H
#define TEMPLATE_APP_PREFERENCES_DIALOG_H

#include <QDialog>

class QLineEdit;

class PreferencesDialog final : public QDialog {
    Q_OBJECT

public:
    explicit PreferencesDialog(QWidget* parent = nullptr);

private:
    QLineEdit* m_welcomeEdit = nullptr;
};

#endif // TEMPLATE_APP_PREFERENCES_DIALOG_H
