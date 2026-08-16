#ifndef TEMPLATE_APP_PREFERENCES_DIALOG_H
#define TEMPLATE_APP_PREFERENCES_DIALOG_H

#include <QDialog>

class QSpinBox;

class PreferencesDialog final : public QDialog {
    Q_OBJECT

public:
    explicit PreferencesDialog(QWidget* parent = nullptr);

    int logRetentionDays() const;

signals:
    void openLogDirectoryRequested();
    void exportLogsRequested();

private:
    QSpinBox* m_logRetentionSpinBox = nullptr;
};

#endif // TEMPLATE_APP_PREFERENCES_DIALOG_H
