#ifndef APP_BASE_CONTEXT_H
#define APP_BASE_CONTEXT_H

#include <QString>
#include <QStringList>

class AppBaseContext final {
public:
    static QString displayName();
    static QString organizationName();
    static QString organizationDomain();
    static QString configFileName();
    static QString configFilePath();
    static QString logDirPath();
    static QString translationPrefix();
    static QString translationDirPath();
    static QString translationFileName(const QString& language);
    static QStringList languageCandidates(const QString& language);
};

#endif // APP_BASE_CONTEXT_H
