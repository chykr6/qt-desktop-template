#ifndef TEMPLATE_APP_RELEASE_NOTES_DIALOG_H
#define TEMPLATE_APP_RELEASE_NOTES_DIALOG_H

#include <QDialog>

class ReleaseNotesDialog final : public QDialog {
    Q_OBJECT

public:
    explicit ReleaseNotesDialog(QWidget* parent = nullptr);
};

#endif // TEMPLATE_APP_RELEASE_NOTES_DIALOG_H
