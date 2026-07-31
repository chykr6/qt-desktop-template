#ifndef TEMPLATE_APP_PRODUCT_PREFERENCES_H
#define TEMPLATE_APP_PRODUCT_PREFERENCES_H

#include <QString>

class ProductPreferences final {
public:
    static QString welcomeText();
    static void setWelcomeText(const QString& text);
    static int logRetentionDays();
};

#endif // TEMPLATE_APP_PRODUCT_PREFERENCES_H
