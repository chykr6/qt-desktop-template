#ifndef APP_SHELL_MAIN_WINDOW_H
#define APP_SHELL_MAIN_WINDOW_H

#include <QMainWindow>

class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void openPreferences();
    void openAbout();

private:
    void createMenus();
};

#endif // APP_SHELL_MAIN_WINDOW_H
