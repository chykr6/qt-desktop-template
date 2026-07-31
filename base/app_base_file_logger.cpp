#include "app_base_file_logger.h"

#include "base/app_base_context.h"

#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMutex>

#ifdef Q_OS_WIN
#include <cstdio>
#include <windows.h>
#endif

#include <vector>

namespace {
QMutex g_logMutex;
std::shared_ptr<spdlog::logger> g_logger;
spdlog::level::level_enum g_logLevel = spdlog::level::info;
bool g_consoleEnabled = false;

#ifndef APP_LOG_LEVEL
#define APP_LOG_LEVEL SPDLOG_LEVEL_INFO
#endif

#ifndef APP_LOG_CONSOLE
#define APP_LOG_CONSOLE 0
#endif

#ifndef APP_LOG_OWN_CONSOLE
#define APP_LOG_OWN_CONSOLE 0
#endif

spdlog::level::level_enum configuredLogLevel() {
#if APP_LOG_LEVEL == SPDLOG_LEVEL_TRACE
    return spdlog::level::trace;
#elif APP_LOG_LEVEL == SPDLOG_LEVEL_DEBUG
    return spdlog::level::debug;
#elif APP_LOG_LEVEL == SPDLOG_LEVEL_INFO
    return spdlog::level::info;
#elif APP_LOG_LEVEL == SPDLOG_LEVEL_WARN
    return spdlog::level::warn;
#elif APP_LOG_LEVEL == SPDLOG_LEVEL_ERROR
    return spdlog::level::err;
#elif APP_LOG_LEVEL == SPDLOG_LEVEL_CRITICAL
    return spdlog::level::critical;
#else
    return spdlog::level::off;
#endif
}

QString logLevelName(spdlog::level::level_enum level) {
    const spdlog::string_view_t levelName = spdlog::level::to_string_view(level);
    return QString::fromLatin1(levelName.data(), int(levelName.size()));
}

bool configuredConsoleEnabled() {
#if APP_LOG_CONSOLE
    return true;
#else
    return false;
#endif
}

bool configuredOwnConsoleEnabled() {
#if APP_LOG_OWN_CONSOLE
    return true;
#else
    return false;
#endif
}

void redirectStandardStreamsToConsole() {
#ifdef Q_OS_WIN
    FILE* stream = nullptr;
    freopen_s(&stream, "CONOUT$", "w", stdout);
    freopen_s(&stream, "CONOUT$", "w", stderr);
    freopen_s(&stream, "CONIN$", "r", stdin);
#endif
}

void openOwnConsoleIfNeeded() {
#ifdef Q_OS_WIN
    if (!configuredOwnConsoleEnabled()) {
        return;
    }

    if (AllocConsole() == 0) {
        return;
    }

    SetConsoleTitleW((AppBaseContext::displayName() + QStringLiteral(" Debug Log")).toStdWString().c_str());
    redirectStandardStreamsToConsole();
#endif
}

void configureConsoleEncoding() {
#ifdef Q_OS_WIN
    HANDLE outputHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD outputMode = 0;
    if (outputHandle != nullptr && outputHandle != INVALID_HANDLE_VALUE && GetConsoleMode(outputHandle, &outputMode)) {
        SetConsoleOutputCP(CP_UTF8);
    }

    HANDLE inputHandle = GetStdHandle(STD_INPUT_HANDLE);
    DWORD inputMode = 0;
    if (inputHandle != nullptr && inputHandle != INVALID_HANDLE_VALUE && GetConsoleMode(inputHandle, &inputMode)) {
        SetConsoleCP(CP_UTF8);
    }
#endif
}

QString logDirectoryPath() {
    return AppBaseContext::logDirPath();
}

QString logFilePath(const QDate& date) {
    return QDir(logDirectoryPath())
        .filePath(QStringLiteral("log_%1.txt").arg(date.toString(QStringLiteral("yyyyMMdd"))));
}

spdlog::filename_t logFileName(const QString& path) {
#if defined(_WIN32) && defined(SPDLOG_WCHAR_FILENAMES)
    return path.toStdWString();
#else
    return path.toStdString();
#endif
}

void messageHandler(QtMsgType type, const QMessageLogContext& context, const QString& message) {
    QMutexLocker locker(&g_logMutex);
    if (!g_logger) {
        return;
    }

    if ((type == QtDebugMsg || type == QtInfoMsg) && g_logLevel > spdlog::level::debug) {
        return;
    }

    QString line = message;
    if (context.file) {
        line += QStringLiteral(" (%1:%2)").arg(QString::fromUtf8(context.file)).arg(context.line);
    }

    if (type == QtDebugMsg) {
        g_logger->debug("{}", line.toStdString());
    } else if (type == QtInfoMsg) {
        g_logger->info("{}", line.toStdString());
    } else if (type == QtWarningMsg) {
        g_logger->warn("{}", line.toStdString());
    } else if (type == QtCriticalMsg) {
        g_logger->error("{}", line.toStdString());
    } else {
        g_logger->critical("{}", line.toStdString());
    }
}

void setError(QString* errorMessage, const QString& message) {
    if (errorMessage) {
        *errorMessage = message;
    }
}

QString userMessage(const char* sourceText) {
    return QCoreApplication::translate("UserMessages", sourceText);
}
} // namespace

void AppBaseFileLogger::install(int retentionDays) {
    const QString dirPath = logDirectoryPath();
    QDir().mkpath(dirPath);
    cleanupOldLogs(dirPath, QDate::currentDate(), retentionDays);

    const spdlog::level::level_enum level = configuredLogLevel();
    const bool consoleEnabled = configuredConsoleEnabled();

    std::vector<spdlog::sink_ptr> sinks;
    sinks.push_back(
        std::make_shared<spdlog::sinks::basic_file_sink_mt>(logFileName(logFilePath(QDate::currentDate())), true));
    if (consoleEnabled) {
        openOwnConsoleIfNeeded();
        configureConsoleEncoding();
        sinks.push_back(std::make_shared<spdlog::sinks::stdout_color_sink_mt>());
    }

    QMutexLocker locker(&g_logMutex);
    spdlog::drop("app");
    g_logger = std::make_shared<spdlog::logger>("app", sinks.begin(), sinks.end());
    g_logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] %v");
    g_logger->set_level(level);
    g_logger->flush_on(level);
    g_logLevel = level;
    g_consoleEnabled = consoleEnabled;
    spdlog::register_logger(g_logger);
    spdlog::set_default_logger(g_logger);
    spdlog::set_level(level);
    spdlog::flush_on(level);
    spdlog::debug("logger installed file={} level={} console={}",
                  logFilePath(QDate::currentDate()).toStdString(),
                  spdlog::level::to_string_view(level),
                  consoleEnabled);
    qInstallMessageHandler(messageHandler);
}

bool AppBaseFileLogger::isInstalled() {
    QMutexLocker locker(&g_logMutex);
    return static_cast<bool>(g_logger);
}

bool AppBaseFileLogger::isConsoleEnabled() {
    QMutexLocker locker(&g_logMutex);
    if (!g_logger) {
        return configuredConsoleEnabled();
    }
    return g_consoleEnabled;
}

QString AppBaseFileLogger::currentLogLevelName() {
    QMutexLocker locker(&g_logMutex);
    if (!g_logger) {
        return logLevelName(configuredLogLevel());
    }
    return logLevelName(g_logLevel);
}

QString AppBaseFileLogger::logDirPath() {
    return logDirectoryPath();
}

QString AppBaseFileLogger::currentLogFilePath() {
    return logFilePath(QDate::currentDate());
}

bool AppBaseFileLogger::exportLogs(const QString& targetDirPath, QString* errorMessage) {
    if (targetDirPath.isEmpty()) {
        setError(errorMessage, userMessage("Target directory is empty."));
        return false;
    }

    QDir sourceDir(logDirectoryPath());
    if (!sourceDir.exists()) {
        setError(errorMessage, userMessage("Log directory does not exist."));
        return false;
    }

    QDir targetParent(targetDirPath);
    if (!targetParent.exists() && !QDir().mkpath(targetDirPath)) {
        setError(errorMessage, userMessage("Cannot create target directory."));
        return false;
    }

    const QString bundleName = QStringLiteral("%1_logs_%2")
                                   .arg(AppBaseContext::translationPrefix(),
                                        QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss")));
    const QString bundlePath = QDir(targetDirPath).filePath(bundleName);
    if (!QDir().mkpath(bundlePath)) {
        setError(errorMessage, userMessage("Cannot create log export folder."));
        return false;
    }

    if (spdlog::default_logger()) {
        spdlog::default_logger()->flush();
    }

    const QFileInfoList files = sourceDir.entryInfoList({QStringLiteral("log_*.txt")}, QDir::Files, QDir::Name);
    if (files.isEmpty()) {
        setError(errorMessage, userMessage("No log files to export."));
        return false;
    }

    QDir bundleDir(bundlePath);
    for (const QFileInfo& file : files) {
        const QString targetPath = bundleDir.filePath(file.fileName());
        QFile::remove(targetPath);
        if (!QFile::copy(file.absoluteFilePath(), targetPath)) {
            setError(errorMessage, userMessage("Cannot copy log file: %1").arg(file.fileName()));
            return false;
        }
    }

    return true;
}

void AppBaseFileLogger::cleanupOldLogs(const QString& logDirPath, const QDate& today, int retentionDays) {
    QDir dir(logDirPath);
    const QFileInfoList files = dir.entryInfoList({QStringLiteral("log_*.txt")}, QDir::Files);
    for (const QFileInfo& file : files) {
        const QString baseName = file.completeBaseName();
        const QDate date = QDate::fromString(baseName.mid(4), QStringLiteral("yyyyMMdd"));
        if (date.isValid() && date.daysTo(today) > retentionDays) {
            QFile::remove(file.absoluteFilePath());
        }
    }
}
