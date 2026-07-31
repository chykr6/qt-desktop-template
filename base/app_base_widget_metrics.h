#ifndef APP_BASE_WIDGET_METRICS_H
#define APP_BASE_WIDGET_METRICS_H

#include <QString>

class QComboBox;
class QSpinBox;

class AppBaseWidgetMetrics final {
public:
    static int spinBoxWidthForText(const QSpinBox* spinBox, const QString& text);
    static int comboBoxWidthForText(const QComboBox* comboBox, const QString& text);
};

#endif // APP_BASE_WIDGET_METRICS_H
