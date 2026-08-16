#include "preferences_dialog.h"

#include "product_preferences.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

PreferencesDialog::PreferencesDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle(tr("Preferences"));
    setModal(true);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(10);

    auto* logsGroup = new QGroupBox(tr("Logs"), this);
    auto* logsLayout = new QVBoxLayout(logsGroup);
    auto* retentionLayout = new QFormLayout();
    m_logRetentionSpinBox = new QSpinBox(logsGroup);
    m_logRetentionSpinBox->setRange(1, 90);
    m_logRetentionSpinBox->setSuffix(tr(" days"));
    m_logRetentionSpinBox->setValue(ProductPreferences::logRetentionDays());
    retentionLayout->addRow(tr("Keep logs for:"), m_logRetentionSpinBox);
    logsLayout->addLayout(retentionLayout);

    auto* logButtonsLayout = new QHBoxLayout();
    auto* openLogButton = new QPushButton(tr("Open Log Directory"), logsGroup);
    auto* exportLogButton = new QPushButton(tr("Export Logs..."), logsGroup);
    logButtonsLayout->addWidget(openLogButton);
    logButtonsLayout->addWidget(exportLogButton);
    logButtonsLayout->addStretch();
    logsLayout->addLayout(logButtonsLayout);
    connect(openLogButton, &QPushButton::clicked, this, &PreferencesDialog::openLogDirectoryRequested);
    connect(exportLogButton, &QPushButton::clicked, this, &PreferencesDialog::exportLogsRequested);
    mainLayout->addWidget(logsGroup);
    mainLayout->addStretch();

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    mainLayout->addWidget(buttons);
}

int PreferencesDialog::logRetentionDays() const {
    return m_logRetentionSpinBox ? m_logRetentionSpinBox->value() : ProductPreferences::logRetentionDays();
}
