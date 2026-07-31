#ifndef APP_BASE_FILE_LOGGER_H
#define APP_BASE_FILE_LOGGER_H

#include <QDate>
#include <QString>

class AppBaseFileLogger final {
public:
    static void install(int retentionDays = 7);
    static bool isInstalled();
    static bool isConsoleEnabled();
    static QString currentLogLevelName();
    static QString logDirPath();
    static QString currentLogFilePath();
    static bool exportLogs(const QString& targetDirPath, QString* errorMessage = nullptr);
    static void cleanupOldLogs(const QString& logDirPath, const QDate& today, int retentionDays);
};

#endif // APP_BASE_FILE_LOGGER_H
