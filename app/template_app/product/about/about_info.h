#ifndef TEMPLATE_APP_ABOUT_INFO_H
#define TEMPLATE_APP_ABOUT_INFO_H

#include <QString>
#include <QVector>

struct AboutInfoRow {
    QString label;
    QString value;
    QString link;
};

class AboutInfo final {
public:
    static QVector<AboutInfoRow> buildRows();
    static QString buildCopyText();
};

#endif // TEMPLATE_APP_ABOUT_INFO_H
