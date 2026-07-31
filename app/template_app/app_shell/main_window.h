#ifndef TEMPLATE_APP_MAIN_WINDOW_H
#define TEMPLATE_APP_MAIN_WINDOW_H

#include <QMainWindow>

class QLabel;
class QPlainTextEdit;

class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    void closeEvent(QCloseEvent* event) override;

private:
    void createMenus();
    void createToolbar();
    void createStatusBar();
    void appendLog(const QString& message);
    void showPreferences();
    void showAbout();
    void showReleaseNotes();

    QPlainTextEdit* m_logView = nullptr;
    QLabel* m_statusLabel = nullptr;
};

#endif // TEMPLATE_APP_MAIN_WINDOW_H
