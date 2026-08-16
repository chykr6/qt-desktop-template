#include "product_log_workflow.h"

#include "base/app_base_file_logger.h"

#include <QCoreApplication>
#include <QDate>
#include <QDesktopServices>
#include <QDir>
#include <QUrl>

namespace {
void setError(QString* errorMessage, const QString& message) {
    if (errorMessage) {
        *errorMessage = message;
    }
}
} // namespace

bool ProductLogWorkflow::openLogDirectory(QString* errorMessage) {
    const QString logDirPath = AppBaseFileLogger::logDirPath();
    QDir().mkpath(logDirPath);
    if (!QDesktopServices::openUrl(QUrl::fromLocalFile(logDirPath))) {
        setError(errorMessage, QCoreApplication::translate("UserMessages", "Cannot open log directory."));
        return false;
    }
    return true;
}

bool ProductLogWorkflow::exportLogs(const QString& targetDirPath, QString* errorMessage) {
    return AppBaseFileLogger::exportLogs(targetDirPath, errorMessage);
}

void ProductLogWorkflow::cleanupOldLogs(int retentionDays) {
    AppBaseFileLogger::cleanupOldLogs(AppBaseFileLogger::logDirPath(), QDate::currentDate(), retentionDays);
}
