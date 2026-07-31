#include <QtTest/QtTest>

#include "base/app_base_file_logger.h"

#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/spdlog.h>

#include <QDir>
#include <QTemporaryDir>

namespace {

spdlog::filename_t spdlogFileName(const QString& path) {
#if defined(_WIN32) && defined(SPDLOG_WCHAR_FILENAMES)
    return path.toStdWString();
#else
    return path.toStdString();
#endif
}

} // namespace

class TestAppBaseFileLogger : public QObject {
    Q_OBJECT

private slots:
    void cleanupOldLogsRemovesFilesOlderThanRetention();
    void exportLogsCopiesLogBundle();
    void unicodeFileSinkWritesInUnicodeDirectory();
};

void TestAppBaseFileLogger::cleanupOldLogsRemovesFilesOlderThanRetention() {
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    QDir dir(tempDir.path());
    const QDate today(2026, 5, 24);

    QVERIFY(QFile(dir.filePath(QStringLiteral("log_20260516.txt"))).open(QIODevice::WriteOnly));
    QVERIFY(QFile(dir.filePath(QStringLiteral("log_20260517.txt"))).open(QIODevice::WriteOnly));
    QVERIFY(QFile(dir.filePath(QStringLiteral("log_invalid.txt"))).open(QIODevice::WriteOnly));

    AppBaseFileLogger::cleanupOldLogs(tempDir.path(), today, 7);

    QVERIFY(!QFile::exists(dir.filePath(QStringLiteral("log_20260516.txt"))));
    QVERIFY(QFile::exists(dir.filePath(QStringLiteral("log_20260517.txt"))));
    QVERIFY(QFile::exists(dir.filePath(QStringLiteral("log_invalid.txt"))));
}

void TestAppBaseFileLogger::exportLogsCopiesLogBundle() {
    QTemporaryDir targetDir;
    QVERIFY(targetDir.isValid());

    QDir logDir(AppBaseFileLogger::logDirPath());
    QVERIFY(QDir().mkpath(logDir.path()));
    const QString logFilePath = logDir.filePath(QStringLiteral("log_20990101.txt"));
    QFile::remove(logFilePath);
    QFile logFile(logFilePath);
    QVERIFY(logFile.open(QIODevice::WriteOnly));
    QCOMPARE(logFile.write("hello\n"), qint64(6));
    logFile.close();

    QString errorMessage;
    QVERIFY2(AppBaseFileLogger::exportLogs(targetDir.path(), &errorMessage), qPrintable(errorMessage));

    QDir target(targetDir.path());
    const QFileInfoList bundles = target.entryInfoList({QStringLiteral("*_logs_*")}, QDir::Dirs | QDir::NoDotAndDotDot);
    QCOMPARE(bundles.size(), 1);
    QVERIFY(QFile::exists(QDir(bundles.first().absoluteFilePath()).filePath(QStringLiteral("log_20990101.txt"))));
    QFile::remove(logFilePath);
}

void TestAppBaseFileLogger::unicodeFileSinkWritesInUnicodeDirectory() {
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    QDir dir(tempDir.path());
    QVERIFY(dir.mkpath(QStringLiteral("中文路径")));
    const QString logFilePath = dir.filePath(QStringLiteral("中文路径/log_启动.txt"));

    auto sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(spdlogFileName(logFilePath), true);
    spdlog::logger logger("unicode-file-sink-test", sink);
    logger.info("hello");
    logger.flush();

    QFile logFile(logFilePath);
    QVERIFY(logFile.exists());
    QVERIFY(logFile.size() > 0);
}

QTEST_GUILESS_MAIN(TestAppBaseFileLogger)
#include "test_app_base_file_logger.moc"
