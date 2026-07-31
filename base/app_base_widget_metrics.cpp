#include "app_base_widget_metrics.h"

#include <QComboBox>
#include <QFontMetrics>
#include <QSize>
#include <QSpinBox>
#include <QStyle>
#include <QStyleOptionComboBox>
#include <QStyleOptionSpinBox>

namespace {
constexpr int kTextPadding = 12;
}

int AppBaseWidgetMetrics::spinBoxWidthForText(const QSpinBox* spinBox, const QString& text) {
    if (!spinBox) {
        return 0;
    }

    QStyleOptionSpinBox option;
    option.initFrom(spinBox);
    option.frame = spinBox->hasFrame();
    option.buttonSymbols = spinBox->buttonSymbols();

    const QFontMetrics metrics(spinBox->font());
    const QSize contentSize(metrics.horizontalAdvance(text) + kTextPadding,
                            qMax(metrics.height(), spinBox->sizeHint().height()));
    const QSize styledSize = spinBox->style()->sizeFromContents(QStyle::CT_SpinBox, &option, contentSize, spinBox);
    return qMax(spinBox->sizeHint().width(), styledSize.width());
}

int AppBaseWidgetMetrics::comboBoxWidthForText(const QComboBox* comboBox, const QString& text) {
    if (!comboBox) {
        return 0;
    }

    QStyleOptionComboBox option;
    option.initFrom(comboBox);
    option.editable = comboBox->isEditable();
    option.currentText = text;
    option.frame = comboBox->hasFrame();

    const QFontMetrics metrics(comboBox->font());
    const QSize contentSize(metrics.horizontalAdvance(text) + kTextPadding,
                            qMax(metrics.height(), comboBox->sizeHint().height()));
    const QSize styledSize = comboBox->style()->sizeFromContents(QStyle::CT_ComboBox, &option, contentSize, comboBox);
    return qMax(comboBox->sizeHint().width(), styledSize.width());
}
