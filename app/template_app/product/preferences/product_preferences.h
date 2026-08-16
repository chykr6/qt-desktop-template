#ifndef TEMPLATE_APP_PRODUCT_PREFERENCES_H
#define TEMPLATE_APP_PRODUCT_PREFERENCES_H

class ProductPreferences final {
public:
    static int logRetentionDays();
    static void setLogRetentionDays(int days);
};

#endif // TEMPLATE_APP_PRODUCT_PREFERENCES_H
