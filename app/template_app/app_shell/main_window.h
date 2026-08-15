#ifndef APP_SHELL_MAIN_WINDOW_H
#define APP_SHELL_MAIN_WINDOW_H

#include <QMainWindow>

class MainWindow final : public QMainWindow {
public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    void closeEvent(QCloseEvent* event) override;
};

#endif // APP_SHELL_MAIN_WINDOW_H
