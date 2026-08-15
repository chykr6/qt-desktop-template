#include "app_base_context.h"

#include <QCoreApplication>
#include <QDir>
#include <QLocale>
#include <QRegularExpression>

#ifndef APP_DISPLAY_NAME
#define APP_DISPLAY_NAME "Qt Desktop Template"
#endif

#ifndef APP_ORGANIZATION_NAME
#define APP_ORGANIZATION_NAME "Example Organization"
#endif

#ifndef APP_ORGANIZATION_DOMAIN
#define APP_ORGANIZATION_DOMAIN "example.org"
#endif

#ifndef APP_CONFIG_FILE_NAME
#define APP_CONFIG_FILE_NAME "qt_desktop_template.ini"
#endif

#ifndef APP_TRANSLATION_PREFIX
#define APP_TRANSLATION_PREFIX "qt_desktop_template"
#endif

namespace {
void appendUnique(QStringList* items, const QString& value) {
    if (!value.isEmpty() && !items->contains(value)) {
        items->append(value);
    }
}
} // namespace

QString AppBaseContext::displayName() {
    return QStringLiteral(APP_DISPLAY_NAME);
}

QString AppBaseContext::organizationName() {
    return QStringLiteral(APP_ORGANIZATION_NAME);
}

QString AppBaseContext::organizationDomain() {
    return QStringLiteral(APP_ORGANIZATION_DOMAIN);
}

QString AppBaseContext::configFileName() {
    return QStringLiteral(APP_CONFIG_FILE_NAME);
}

QString AppBaseContext::configFilePath() {
    return QDir(QCoreApplication::applicationDirPath()).filePath(configFileName());
}

QString AppBaseContext::logDirPath() {
    return QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("logs"));
}

QString AppBaseContext::translationPrefix() {
    return QStringLiteral(APP_TRANSLATION_PREFIX);
}

QString AppBaseContext::translationDirPath() {
    return QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("i18n"));
}

QString AppBaseContext::translationFileName(const QString& language) {
    return QStringLiteral("%1_%2.qm").arg(translationPrefix(), language);
}

QStringList AppBaseContext::languageCandidates(const QString& language) {
    QString normalized = language.trimmed();
    if (normalized.isEmpty()) {
        normalized = QLocale::system().name();
    }

    const QString hyphen = normalized;
    const QString underscore = normalized;
    QStringList candidates;

    appendUnique(&candidates, QString(hyphen).replace(QLatin1Char('_'), QLatin1Char('-')));
    appendUnique(&candidates, QString(underscore).replace(QLatin1Char('-'), QLatin1Char('_')));

    const int separatorIndex = normalized.indexOf(QRegularExpression(QStringLiteral("[-_]")));
    if (separatorIndex > 0) {
        appendUnique(&candidates, normalized.left(separatorIndex));
    }

    return candidates;
}
