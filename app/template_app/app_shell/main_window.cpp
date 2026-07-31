#include "main_window.h"

#include "base/app_base_context.h"
#include "base/app_base_logger.h"
#include "base/app_base_settings.h"
#include "product/about/about_dialog.h"
#include "product/logging/product_log_workflow.h"
#include "product/preferences/preferences_dialog.h"
#include "product/release_notes/release_notes_dialog.h"

#include <QAction>
#include <QCloseEvent>
#include <QLabel>
#include <QMenuBar>
#include <QPlainTextEdit>
#include <QStatusBar>
#include <QToolBar>

#include <spdlog/spdlog.h>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(AppBaseContext::displayName());
    resize(900, 600);
    createMenus();
    createToolbar();
    createStatusBar();

    m_logView = new QPlainTextEdit(this);
    m_logView->setReadOnly(true);
    m_logView->setPlaceholderText(tr("Application log output"));
    setCentralWidget(m_logView);
    AppBaseSettings().restoreMainWindow(this);
    appendLog(tr("Application started."));
}

void MainWindow::closeEvent(QCloseEvent* event) {
    AppBaseSettings().saveMainWindow(this);
    QMainWindow::closeEvent(event);
}

void MainWindow::createMenus() {
    auto* fileMenu = menuBar()->addMenu(tr("&File"));
    auto* preferences = fileMenu->addAction(tr("Preferences..."));
    connect(preferences, &QAction::triggered, this, &MainWindow::showPreferences);
    fileMenu->addSeparator();
    fileMenu->addAction(tr("E&xit"), this, &QWidget::close);

    auto* viewMenu = menuBar()->addMenu(tr("&View"));
    viewMenu->addAction(tr("Clear Log"), this, [this] { m_logView->clear(); });

    auto* helpMenu = menuBar()->addMenu(tr("&Help"));
    helpMenu->addAction(tr("Release Notes"), this, &MainWindow::showReleaseNotes);
    helpMenu->addAction(tr("About"), this, &MainWindow::showAbout);
}

void MainWindow::createToolbar() {
    auto* toolbar = addToolBar(tr("Main Toolbar"));
    toolbar->setObjectName(QStringLiteral("mainToolbar"));
    toolbar->addAction(tr("Log"), this, [this] { appendLog(tr("Toolbar action invoked.")); });
    toolbar->addAction(tr("Preferences"), this, &MainWindow::showPreferences);
}

void MainWindow::createStatusBar() {
    m_statusLabel = new QLabel(tr("Ready"), this);
    statusBar()->addPermanentWidget(m_statusLabel);
}

void MainWindow::appendLog(const QString& message) {
    if (m_logView) {
        m_logView->appendPlainText(message);
    }
    if (m_statusLabel) {
        m_statusLabel->setText(message);
    }
    auto logger = AppBaseLogger::category(AppBaseLogger::appCategory());
    if (logger) {
        logger->info("{}", message.toStdString());
    }
}

void MainWindow::showPreferences() {
    PreferencesDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        appendLog(tr("Preferences saved."));
    }
}

void MainWindow::showAbout() {
    AboutDialog dialog(this);
    dialog.exec();
}

void MainWindow::showReleaseNotes() {
    ReleaseNotesDialog dialog(this);
    dialog.exec();
}
