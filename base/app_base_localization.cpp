#include "app_base_localization.h"

#include "base/app_base_context.h"

#include <QDir>
#include <QLocale>
#include <QSettings>
#include <QTranslator>

namespace {
class QtStandardButtonZhTranslator final : public QTranslator {
public:
    explicit QtStandardButtonZhTranslator(QObject* parent = nullptr) : QTranslator(parent) {}

    QString translate(const char*, const char* sourceText, const char*, int) const override {
        const QString source = QString::fromLatin1(sourceText ? sourceText : "");
        if (source == QStringLiteral("OK")) {
            return QStringLiteral("确定");
        }
        if (source == QStringLiteral("Cancel")) {
            return QStringLiteral("取消");
        }
        if (source == QStringLiteral("&OK")) {
            return QStringLiteral("确定(&O)");
        }
        if (source == QStringLiteral("&Cancel")) {
            return QStringLiteral("取消(&C)");
        }
        if (source == QStringLiteral("Yes") || source == QStringLiteral("&Yes")) {
            return QStringLiteral("是");
        }
        if (source == QStringLiteral("No") || source == QStringLiteral("&No")) {
            return QStringLiteral("否");
        }
        if (source == QStringLiteral("Close") || source == QStringLiteral("&Close")) {
            return QStringLiteral("关闭");
        }
        if (source == QStringLiteral("Open") || source == QStringLiteral("&Open")) {
            return QStringLiteral("打开");
        }
        if (source == QStringLiteral("Save") || source == QStringLiteral("&Save")) {
            return QStringLiteral("保存");
        }
        if (source == QStringLiteral("Apply") || source == QStringLiteral("&Apply")) {
            return QStringLiteral("应用");
        }
        if (source == QStringLiteral("Reset") || source == QStringLiteral("&Reset")) {
            return QStringLiteral("重置");
        }
        if (source == QStringLiteral("Help") || source == QStringLiteral("&Help")) {
            return QStringLiteral("帮助");
        }
        if (source == QStringLiteral("Retry") || source == QStringLiteral("&Retry")) {
            return QStringLiteral("重试");
        }
        if (source == QStringLiteral("Ignore") || source == QStringLiteral("&Ignore")) {
            return QStringLiteral("忽略");
        }
        if (source == QStringLiteral("Abort") || source == QStringLiteral("&Abort")) {
            return QStringLiteral("中止");
        }
        if (source == QStringLiteral("Discard") || source == QStringLiteral("&Discard")) {
            return QStringLiteral("放弃");
        }
        if (source == QStringLiteral("Restore Defaults")) {
            return QStringLiteral("恢复默认值");
        }
        return {};
    }
};

QString systemLanguage() {
    return QLocale::system().name();
}

QString configuredLanguage() {
    QSettings settings(AppBaseContext::configFilePath(), QSettings::IniFormat);
    const QString language = settings.value(QStringLiteral("general/language"), QStringLiteral("system")).toString();
    return language == QStringLiteral("system") ? systemLanguage() : language;
}
} // namespace

void AppBaseLocalization::installTranslator(QApplication& app) {
    const QString language = configuredLanguage();

    auto* translator = new QTranslator(&app);
    for (const QString& candidate : AppBaseContext::languageCandidates(language)) {
        const QString qmName = AppBaseContext::translationFileName(candidate);
        const QString diskPath = QDir(AppBaseContext::translationDirPath()).filePath(qmName);
        if (translator->load(diskPath) || translator->load(QStringLiteral(":/i18n/%1").arg(qmName))) {
            app.installTranslator(translator);
            translator = nullptr;
            break;
        }
    }

    delete translator;

    if (language.startsWith(QStringLiteral("zh"))) {
        app.installTranslator(new QtStandardButtonZhTranslator(&app));
    }
}

QString AppBaseLocalization::currentLanguage() {
    return configuredLanguage();
}

void AppBaseLocalization::setLanguage(const QString& language) {
    QSettings settings(AppBaseContext::configFilePath(), QSettings::IniFormat);
    settings.setValue(QStringLiteral("general/language"), language);
}
