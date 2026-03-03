#include "mainwindow.h"

#include <QPlainTextEdit>
#include <QMenuBar>
#include <QMenu>
#include <QToolBar>
#include <QStatusBar>
#include <QMessageBox>
#include <QInputDialog>
#include <QAction>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("QuickPad");
    resize(800, 600);

    editor = new QPlainTextEdit(this);
    editor->setObjectName("editor");
    setCentralWidget(editor);

    createActions();
    createMenus();
    createToolBar();
    createStatusBar();
}

MainWindow::~MainWindow() {}

void MainWindow::createActions()
{
    actionNew = new QAction("New", this);
    actionNew->setObjectName("actionNew");
    actionNew->setShortcut(QKeySequence("Ctrl+N"));

    actionOpen = new QAction("Open", this);
    actionOpen->setObjectName("actionOpen");
    actionOpen->setShortcut(QKeySequence("Ctrl+O"));

    actionSave = new QAction("Save", this);
    actionSave->setObjectName("actionSave");
    actionSave->setShortcut(QKeySequence("Ctrl+S"));

    actionSaveAs = new QAction("Save As", this);
    actionSaveAs->setObjectName("actionSaveAs");

    actionExit = new QAction("Exit", this);
    actionExit->setObjectName("actionExit");
    actionExit->setShortcut(QKeySequence("Ctrl+Q"));

    actionCut = new QAction("Cut", this);
    actionCut->setObjectName("actionCut");

    actionCopy = new QAction("Copy", this);
    actionCopy->setObjectName("actionCopy");

    actionPaste = new QAction("Paste", this);
    actionPaste->setObjectName("actionPaste");

    actionSelectAll = new QAction("Select All", this);
    actionSelectAll->setObjectName("actionSelectAll");

    actionAbout = new QAction("About", this);
    actionAbout->setObjectName("actionAbout");

    connect(actionNew, &QAction::triggered, this, &MainWindow::onNew);
    connect(actionAbout, &QAction::triggered, this, &MainWindow::onAbout);
    connect(actionExit, &QAction::triggered, this, &MainWindow::onExit);
}

void MainWindow::createMenus()
{
    QMenu *fileMenu = menuBar()->addMenu("File");
    fileMenu->addAction(actionNew);
    fileMenu->addAction(actionOpen);
    fileMenu->addAction(actionSave);
    fileMenu->addAction(actionSaveAs);
    fileMenu->addSeparator();
    fileMenu->addAction(actionExit);

    QMenu *editMenu = menuBar()->addMenu("Edit");
    editMenu->addAction(actionCut);
    editMenu->addAction(actionCopy);
    editMenu->addAction(actionPaste);
    editMenu->addAction(actionSelectAll);

    QMenu *helpMenu = menuBar()->addMenu("Help");
    helpMenu->addAction(actionAbout);
}

void MainWindow::createToolBar()
{
    QToolBar *toolBar = addToolBar("Main Toolbar");
    toolBar->addAction(actionNew);
    toolBar->addAction(actionOpen);
    toolBar->addAction(actionSave);
}

void MainWindow::createStatusBar()
{
    statusBar()->showMessage("Ready");
}

void MainWindow::onNew()
{
    bool ok = false;
    QString name = QInputDialog::getText(
        this,
        "New Document",
        "Document name:",
        QLineEdit::Normal,
        "",
        &ok
        );

    if (!ok || name.trimmed().isEmpty())
        return;

    statusBar()->showMessage("Created: " + name, 2000);
}

void MainWindow::onAbout()
{
    QMessageBox::about(
        this,
        "About QuickPad",
        "QuickPad\nUI demonstration project\nQt Widgets"
        );
}

void MainWindow::onExit()
{
    auto result = QMessageBox::question(
        this,
        "Exit",
        "Close the application?"
        );

    if (result == QMessageBox::Yes)
        close();
}
