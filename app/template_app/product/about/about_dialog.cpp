#include "about_dialog.h"

#include "about_info.h"

#include "base/app_base_context.h"

#include <QDesktopServices>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QUrl>
#include <QVBoxLayout>

AboutDialog::AboutDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle(tr("About %1").arg(AppBaseContext::displayName()));
    setModal(true);
    setMinimumWidth(300);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 16);
    mainLayout->setSpacing(16);

    auto* headerLayout = new QHBoxLayout();
    headerLayout->setSpacing(12);
    auto* iconLabel = new QLabel(this);
    iconLabel->setPixmap(windowIcon().pixmap(40, 40));
    iconLabel->setFixedSize(40, 40);
    headerLayout->addWidget(iconLabel, 0, Qt::AlignTop);

    auto* titleLabel = new QLabel(AppBaseContext::displayName(), this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(titleFont.pointSize() + 4);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    headerLayout->addWidget(titleLabel, 1, Qt::AlignVCenter);
    mainLayout->addLayout(headerLayout);

    auto* formLayout = new QFormLayout();
    formLayout->setLabelAlignment(Qt::AlignLeft | Qt::AlignTop);
    formLayout->setFormAlignment(Qt::AlignLeft | Qt::AlignTop);
    formLayout->setHorizontalSpacing(16);
    formLayout->setVerticalSpacing(6);
    const QVector<AboutInfoRow> rows = AboutInfo::buildRows();
    for (const AboutInfoRow& row : rows) {
        auto* label = new QLabel(row.label + QStringLiteral(":"), this);
        auto* value = new QLabel(row.value, this);
        if (!row.link.isEmpty()) {
            value->setText(QStringLiteral("<a href=\"%1\">%2</a>").arg(row.link, row.value.toHtmlEscaped()));
            value->setTextFormat(Qt::RichText);
            value->setTextInteractionFlags(Qt::TextBrowserInteraction);
            value->setOpenExternalLinks(false);
            connect(value, &QLabel::linkActivated, this, [](const QString& link) {
                QDesktopServices::openUrl(QUrl(link));
            });
        } else {
            value->setTextInteractionFlags(Qt::TextSelectableByMouse);
        }
        formLayout->addRow(label, value);
    }
    mainLayout->addLayout(formLayout);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    mainLayout->addWidget(buttons);
}
