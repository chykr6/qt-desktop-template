#include "main_window.h"

#include "base/app_base_context.h"
#include "base/app_base_settings.h"

#include <QCloseEvent>
#include <QMenu>
#include <QMenuBar>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(AppBaseContext::displayName());
    resize(900, 600);

    auto* fileMenu = menuBar()->addMenu(tr("&File"));
    fileMenu->addAction(tr("E&xit"), this, &QWidget::close);
    setCentralWidget(new QWidget(this));
    AppBaseSettings().restoreMainWindow(this);
}

void MainWindow::closeEvent(QCloseEvent* event) {
    AppBaseSettings().saveMainWindow(this);
    QMainWindow::closeEvent(event);
}
