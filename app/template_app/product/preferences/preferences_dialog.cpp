#include "preferences_dialog.h"

#include "product_preferences.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>

PreferencesDialog::PreferencesDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle(tr("Preferences"));
    m_welcomeEdit = new QLineEdit(ProductPreferences::welcomeText(), this);
    auto* form = new QFormLayout(this);
    form->addRow(tr("Welcome text"), m_welcomeEdit);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    form->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, this, [this] {
        ProductPreferences::setWelcomeText(m_welcomeEdit->text());
        accept();
    });
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}
