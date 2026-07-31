#include "app_base_style.h"

#include "base/app_base_context.h"

#include <QEvent>
#include <QFile>
#include <QHash>
#include <QPalette>
#include <QSettings>
#include <QStringList>
#include <QTextStream>
#include <QTimer>
#include <QWidget>

#include <algorithm>

#ifdef Q_OS_WIN
#include <dwmapi.h>
#include <windows.h>
#endif

namespace {
QString s_qssPath;
bool s_filterInstalled = false;
bool s_applying = false;

void replaceColors(QString& styleSheet, const QHash<QString, QString>& colors) {
    QStringList keys = colors.keys();
    std::sort(
        keys.begin(), keys.end(), [](const QString& left, const QString& right) { return left.size() > right.size(); });

    for (const QString& key : keys) {
        styleSheet.replace(key, colors.value(key));
    }
}

bool isDarkPalette(const QPalette& palette) {
    return palette.color(QPalette::Window).lightness() < 128;
}

bool shouldUseDarkPalette(const QApplication& app) {
    const QString theme = AppBaseStyle::currentTheme();
    if (theme == QStringLiteral("dark")) {
        return true;
    }
    if (theme == QStringLiteral("light")) {
        return false;
    }
    return isDarkPalette(app.palette());
}

void applyNativeTitleBar(QWidget* widget, bool dark) {
    if (!widget || !widget->isWindow()) {
        return;
    }

#ifdef Q_OS_WIN
#ifdef DWMWA_USE_IMMERSIVE_DARK_MODE
    const BOOL enabled = dark ? TRUE : FALSE;
    HWND hwnd = reinterpret_cast<HWND>(widget->winId());
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &enabled, sizeof(enabled));
#else
    Q_UNUSED(dark)
#endif
#else
    Q_UNUSED(dark)
#endif
}

class AppStyleEventFilter final : public QObject {
public:
    explicit AppStyleEventFilter(QApplication* app) : QObject(app), m_app(app) {}

protected:
    bool eventFilter(QObject* watched, QEvent* event) override {
        if (watched == m_app &&
            (event->type() == QEvent::ApplicationPaletteChange || event->type() == QEvent::PaletteChange)) {
            QTimer::singleShot(0, m_app, [app = m_app]() {
                if (app && !s_qssPath.isEmpty() && !s_applying &&
                    AppBaseStyle::currentTheme() == QStringLiteral("system")) {
                    AppBaseStyle::apply(*app, s_qssPath);
                }
            });
        }
        return QObject::eventFilter(watched, event);
    }

private:
    QApplication* m_app = nullptr;
};
} // namespace

void AppBaseStyle::apply(QApplication& app, const QString& qssPath) {
    s_qssPath = qssPath;
    if (!s_filterInstalled) {
        app.installEventFilter(new AppStyleEventFilter(&app));
        s_filterInstalled = true;
    }

    QFile file(qssPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }
    QTextStream in(&file);
    QString styleSheet = in.readAll();

    const bool dark = shouldUseDarkPalette(app);
    replaceColors(styleSheet, dark
        ? QHash<QString, QString>{
              {QStringLiteral("@window"), QStringLiteral("#1f1f1f")},
              {QStringLiteral("@surface"), QStringLiteral("#1f1f1f")},
              {QStringLiteral("@surfaceAlt"), QStringLiteral("#2d2d30")},
              {QStringLiteral("@surfaceHover"), QStringLiteral("#333842")},
              {QStringLiteral("@surfaceChecked"), QStringLiteral("#334155")},
              {QStringLiteral("@border"), QStringLiteral("#3f3f46")},
              {QStringLiteral("@borderStrong"), QStringLiteral("#52525b")},
              {QStringLiteral("@text"), QStringLiteral("#f4f4f5")},
              {QStringLiteral("@textMuted"), QStringLiteral("#a1a1aa")},
              {QStringLiteral("@accent"), QStringLiteral("#60a5fa")},
              {QStringLiteral("@button"), QStringLiteral("#1f1f1f")},
              {QStringLiteral("@buttonHover"), QStringLiteral("#3f3f46")},
              {QStringLiteral("@buttonPressed"), QStringLiteral("#52525b")},
          }
        : QHash<QString, QString>{
              {QStringLiteral("@window"), QStringLiteral("#f6f7f9")},
              {QStringLiteral("@surface"), QStringLiteral("#f6f7f9")},
              {QStringLiteral("@surfaceAlt"), QStringLiteral("#ffffff")},
              {QStringLiteral("@surfaceHover"), QStringLiteral("#e8edf4")},
              {QStringLiteral("@surfaceChecked"), QStringLiteral("#d8e5f7")},
              {QStringLiteral("@border"), QStringLiteral("#d0d5dd")},
              {QStringLiteral("@borderStrong"), QStringLiteral("#b8c0cc")},
              {QStringLiteral("@text"), QStringLiteral("#202124")},
              {QStringLiteral("@textMuted"), QStringLiteral("#667085")},
              {QStringLiteral("@accent"), QStringLiteral("#1a56db")},
              {QStringLiteral("@button"), QStringLiteral("#ffffff")},
              {QStringLiteral("@buttonHover"), QStringLiteral("#eef2f7")},
              {QStringLiteral("@buttonPressed"), QStringLiteral("#e2e8f0")},
          });
    QPalette palette = app.palette();
    const QColor windowColor = dark ? QColor(QStringLiteral("#1f1f1f")) : QColor(QStringLiteral("#f6f7f9"));
    const QColor textColor = dark ? QColor(QStringLiteral("#f4f4f5")) : QColor(QStringLiteral("#202124"));
    const QColor baseColor = dark ? QColor(QStringLiteral("#2d2d30")) : QColor(QStringLiteral("#ffffff"));

    palette.setColor(QPalette::Window, windowColor);
    palette.setColor(QPalette::WindowText, textColor);
    palette.setColor(QPalette::Text, textColor);
    palette.setColor(QPalette::ButtonText, textColor);
    palette.setColor(QPalette::Base, baseColor);
    palette.setColor(QPalette::Button, windowColor);

    s_applying = true;
    app.setPalette(palette);
    app.setStyleSheet(styleSheet);
    s_applying = false;
    refreshNativeTitleBars(app);
}

void AppBaseStyle::refreshNativeTitleBars(QApplication& app) {
    const bool dark = shouldUseDarkPalette(app);
    for (QWidget* widget : app.topLevelWidgets()) {
        applyNativeTitleBar(widget, dark);
    }
}

QString AppBaseStyle::currentTheme() {
    QSettings settings(AppBaseContext::configFilePath(), QSettings::IniFormat);
    return settings.value(QStringLiteral("general/theme"), QStringLiteral("system")).toString();
}

void AppBaseStyle::setTheme(const QString& theme) {
    QSettings settings(AppBaseContext::configFilePath(), QSettings::IniFormat);
    settings.setValue(QStringLiteral("general/theme"), theme);
}
