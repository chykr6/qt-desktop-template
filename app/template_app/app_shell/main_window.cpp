#include "main_window.h"

#include "base/app_base_context.h"
#include "base/app_base_file_logger.h"
#include "base/app_base_settings.h"
#include "product/about/about_dialog.h"
#include "product/logging/product_log_workflow.h"
#include "product/preferences/preferences_dialog.h"
#include "product/preferences/product_preferences.h"

#include <QCloseEvent>
#include <QMenu>
#include <QMenuBar>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(AppBaseContext::displayName());
    resize(900, 600);
    createMenus();
    setCentralWidget(new QWidget(this));
    AppBaseSettings().restoreMainWindow(this);
}

void MainWindow::createMenus() {
    auto* fileMenu = menuBar()->addMenu(tr("&File"));
    fileMenu->addAction(tr("E&xit"), this, &QWidget::close);

    auto* toolsMenu = menuBar()->addMenu(tr("&Tools"));
    toolsMenu->addAction(tr("&Preferences..."), this, &MainWindow::openPreferences);

    auto* helpMenu = menuBar()->addMenu(tr("&Help"));
    helpMenu->addAction(tr("&About..."), this, &MainWindow::openAbout);
}

void MainWindow::openPreferences() {
    PreferencesDialog dialog(this);
    connect(
        &dialog, &PreferencesDialog::openLogDirectoryRequested, this, []() { ProductLogWorkflow::openLogDirectory(); });
    connect(&dialog, &PreferencesDialog::exportLogsRequested, this, []() {
        ProductLogWorkflow::exportLogs(AppBaseFileLogger::logDirPath());
    });
    if (dialog.exec() == QDialog::Accepted) {
        ProductPreferences::setLogRetentionDays(dialog.logRetentionDays());
    }
}

void MainWindow::openAbout() {
    AboutDialog dialog(this);
    dialog.exec();
}

void MainWindow::closeEvent(QCloseEvent* event) {
    AppBaseSettings().saveMainWindow(this);
    QMainWindow::closeEvent(event);
}
