#include "about_info.h"

#include "base/app_base_context.h"

#include <QCoreApplication>
#include <QtGlobal>

namespace {

QString applicationVersionString() {
    const QString version = QCoreApplication::applicationVersion().trimmed();
    return version.isEmpty() ? QStringLiteral("Unknown") : version;
}

QString buildDateString() {
#ifdef APP_BUILD_DATE
    const QString buildDate = QStringLiteral(APP_BUILD_DATE).trimmed();
    return buildDate.isEmpty() ? QStringLiteral("Unknown") : buildDate;
#else
    return QStringLiteral("Unknown");
#endif
}

QString executableArchitectureString() {
#if defined(_M_X64) || defined(__x86_64__) || defined(__amd64__)
    return QStringLiteral("x64");
#elif defined(_M_IX86) || defined(__i386__)
    return QStringLiteral("x86");
#elif defined(_M_ARM64) || defined(__aarch64__)
    return QStringLiteral("arm64");
#elif defined(_M_ARM) || defined(__arm__)
    return QStringLiteral("arm");
#else
    return QStringLiteral("Unknown");
#endif
}

QString aboutLabel(const char* sourceText) {
    return QCoreApplication::translate("AboutInfo", sourceText);
}

} // namespace

QVector<AboutInfoRow> AboutInfo::buildRows() {
    return {
        {aboutLabel(QT_TRANSLATE_NOOP("AboutInfo", "Version")), applicationVersionString(), {}},
        {aboutLabel(QT_TRANSLATE_NOOP("AboutInfo", "Build Date")), buildDateString(), {}},
        {aboutLabel(QT_TRANSLATE_NOOP("AboutInfo", "Architecture")), executableArchitectureString(), {}},
        {aboutLabel(QT_TRANSLATE_NOOP("AboutInfo", "Organization")), AppBaseContext::organizationName(), {}},
    };
}

QString AboutInfo::buildCopyText() {
    QString text = AppBaseContext::displayName();
    const QVector<AboutInfoRow> rows = buildRows();
    for (const AboutInfoRow& row : rows) {
        text += QStringLiteral("\n%1: %2").arg(row.label, row.value);
    }
    return text;
}
