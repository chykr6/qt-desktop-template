#include "release_notes_dialog.h"

#include <QDialogButtonBox>
#include <QLabel>
#include <QVBoxLayout>

ReleaseNotesDialog::ReleaseNotesDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle(tr("Release Notes"));
    auto* layout = new QVBoxLayout(this);
    auto* notes = new QLabel(tr("Version 0.1.0\n\nInitial Qt Widgets template release."), this);
    notes->setTextFormat(Qt::PlainText);
    layout->addWidget(notes);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok, this);
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
}
