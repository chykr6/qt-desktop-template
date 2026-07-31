#ifndef APP_BASE_LOCALIZATION_H
#define APP_BASE_LOCALIZATION_H

#include <QApplication>

class AppBaseLocalization final {
public:
    static void installTranslator(QApplication& app);
    static QString currentLanguage();
    static void setLanguage(const QString& language);
};

#endif // APP_BASE_LOCALIZATION_H
