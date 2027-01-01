#include "MainWindow.h"
#include "RecentFilesMenu.h"
#include "editor/Editor.h"
#include "editor/EditorToolBar.h"
#include "FindText.h"
#include "editor/Navigation.h"
#include "TrayIcon.h"
#include "core/Application.h"
#include "core/Exception.h"
#include "core/Exporter.h"
#include "settings/FileSettings.h"
#include "dialog/Preferences.h"
#include "dialog/FindAllNotes.h"
#include "window/birthday/BirthdayTable.h"
#include "window/task/TaskTable.h"
#include "window/reminder/ReminderTable.h"
#include "window/reminder/ReminderEditor.h"
#include "window/PasswordGenerator.h"
#include "outliner/Outliner.h"
#include "database/Database.h"
#include "hotkey/GlobalHotkey.h"
#include "server/HttpServerManager.h"
#include <QSplitter>
#include <QMenuBar>
#include <QToolBar>
#include <QToolButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QFileDialog>
#include <QInputDialog>
#include <QScreen>
#include <QDesktopServices>
#include <QFile>
#include <QFileInfo>
#include <QCloseEvent>

MainWindow::MainWindow() {
    setWindowTitle(Application::Name);

    m_fileSettings = new FileSettings(this);

    m_splitter = new QSplitter;
    setCentralWidget(m_splitter);

    m_database = new Database(this);
    m_serverManager = new HttpServerManager(m_database, this);

    m_globalHotkey = new GlobalHotkey(this);
    connect(m_globalHotkey, &GlobalHotkey::activated, this, &MainWindow::onGlobalActivated);

    m_trayIcon = new TrayIcon(this);
    m_navigation = new Navigation(this);

    setupSplitter();
    createActions();

    connect(m_navigation, &Navigation::navigate, this, &MainWindow::openNote);
    connect(m_editor, &Editor::focusLost, this, &MainWindow::onEditorFocusLost);
    connect(m_editor, &Editor::leave, m_outliner, qOverload<>(&Outliner::setFocus));

    setCurrentFile("");
    readSettings();
}

void MainWindow::quit() {
    writeSettings();
    QCoreApplication::quit();
}

void MainWindow::readSettings() {
    applyHotSettings();

    if (!restoreGeometry(m_fileSettings->mainWindowGeometry())) {
        resize(screen()->size() * 0.75);
        move(screen()->availableGeometry().center() - rect().center());
    }

    m_splitter->restoreState(m_fileSettings->mainWindowSplitter());
    load(m_fileSettings->applicationFilePath());

    if (!m_fileSettings->applicationMinimizeOnStartup()) {
        show();
    }
}

void MainWindow::writeSettings() {
    m_fileSettings->setMainWindowGeometry(saveGeometry());
    m_fileSettings->setMainWindowSplitter(m_splitter->saveState());

    m_fileSettings->setApplicationFilePath(m_currentFile);
    m_fileSettings->setRecentFiles(m_recentFilesMenu->recentFiles());
}

void MainWindow::applyHotSettings() {
    try {
        m_trayIcon->setVisible(!m_fileSettings->applicationHideTrayIcon());
        m_editorToolBar->setSymbolsCountVisible(m_fileSettings->editorShowSymbolsCount());
        m_editor->applySettings(m_fileSettings);
        m_globalHotkey->applySettings(m_fileSettings);
        m_serverManager->applySettings(m_fileSettings);
    } catch (const Exception& e) {
        openErrorDialog(e.error());
    }
}

void MainWindow::setupSplitter() {
    m_outliner = new Outliner(m_database);
    connect(m_outliner, &Outliner::noteChanged, m_navigation, &Navigation::go);
    connect(m_outliner, &Outliner::noteChanged, this, &MainWindow::openNote);

    m_editor = new Editor;
    m_editorToolBar = new EditorToolBar(m_navigation, m_editor);
    m_findText = new FindText(m_editor, this);

    connect(m_editor, &QTextEdit::textChanged, this, [this] {
        m_editorToolBar->setSymbolsCount(m_editor->document()->characterCount() - 1);
    });

    connect(m_editorToolBar, &EditorToolBar::saveClicked, this, &MainWindow::save);

    auto editorLayout = new QVBoxLayout;
    editorLayout->setContentsMargins({});
    editorLayout->addWidget(m_editorToolBar);
    editorLayout->addWidget(m_editor);

    auto editorWidget = new QWidget;
    editorWidget->setLayout(editorLayout);

    m_splitter->addWidget(m_outliner);
    m_splitter->addWidget(editorWidget);

    m_splitter->setHandleWidth(1);
    m_splitter->setChildrenCollapsible(false);
    m_splitter->setSizes({ 120, 500 });
}

void MainWindow::createActions() {
    auto fileMenu = menuBar()->addMenu(tr("File"));
    fileMenu->addAction(tr("New..."), Qt::CTRL | Qt::Key_N, this, &MainWindow::create);
    fileMenu->addAction(tr("Open..."), Qt::CTRL | Qt::Key_O, this, &MainWindow::open);

    m_recentFilesMenu = new RecentFilesMenu(m_fileSettings->recentFiles(), this);
    connect(m_recentFilesMenu, &RecentFilesMenu::activated, this, &MainWindow::load);
    fileMenu->addAction(m_recentFilesMenu->menuAction());

    auto saveAction = fileMenu->addAction(tr("Save"), Qt::CTRL | Qt::Key_S, this, &MainWindow::save);

    auto exportAction = fileMenu->addAction(tr("Export All..."), Qt::CTRL | Qt::Key_E, this, &MainWindow::exportAll);
    auto createBackupAction = fileMenu->addAction(tr("Create Backup..."), this, &MainWindow::backup);
    auto closeAction = fileMenu->addAction(tr("Close"), Qt::CTRL | Qt::Key_W, this, &MainWindow::close);

    saveAction->setEnabled(false);
    exportAction->setEnabled(false);
    createBackupAction->setEnabled(false);
    closeAction->setEnabled(false);

    connect(m_editor->document(), &QTextDocument::modificationChanged, saveAction, &QAction::setEnabled);
    connect(this, &MainWindow::noteOpenChanged, exportAction, &QAction::setEnabled);
    connect(this, &MainWindow::noteOpenChanged, createBackupAction, &QAction::setEnabled);
    connect(this, &MainWindow::noteOpenChanged, closeAction, &QAction::setEnabled);

    fileMenu->addSeparator();
    fileMenu->addAction(tr("Hide"), Qt::Key_Escape, this, &MainWindow::hide);
    fileMenu->addSeparator();
    fileMenu->addAction(tr("Exit"), Qt::CTRL | Qt::Key_Q, this, &MainWindow::quit);

    auto editMenu = menuBar()->addMenu(tr("Edit"));
    auto undoAction = editMenu->addAction(tr("Undo"), QKeySequence::Undo, m_editor, &Editor::undo);
    auto redoAction = editMenu->addAction(tr("Redo"), QKeySequence::Redo, m_editor, &Editor::redo);

    editMenu->addSeparator();

    auto cutAction = editMenu->addAction(tr("Cut"), QKeySequence::Cut, m_editor, &Editor::cut);
    auto copyAction = editMenu->addAction(tr("Copy"), QKeySequence::Copy, m_editor, &Editor::copy);
    auto pasteAction = editMenu->addAction(tr("Paste"), QKeySequence::Paste, m_editor, &Editor::paste);
    auto pasteDateAction = editMenu->addAction(tr("Paste Date"), Qt::CTRL | Qt::Key_D, this, &MainWindow::pasteDate);

    editMenu->addSeparator();

    auto selectAllAction = editMenu->addAction(tr("Select All"), QKeySequence::SelectAll, m_editor, &Editor::selectAll);

    editMenu->addSeparator();

    auto findAction = editMenu->addAction(tr("Find..."), QKeySequence::Find, m_findText, &FindText::find);
    auto findAllAction = editMenu->addAction(tr("Find in All Notes..."), Qt::CTRL | Qt::SHIFT | Qt::Key_F, this, &MainWindow::findInAllNotes);
    auto findNextAction = editMenu->addAction(tr("Find Next"), QKeySequence::FindNext, m_findText, &FindText::findNext);
    auto findPreviousAction = editMenu->addAction(tr("Find Previous"), QKeySequence::FindPrevious, m_findText, &FindText::findPrevious);

    editMenu->addSeparator();
    editMenu->addAction(tr("Preferences..."), this, &MainWindow::openPreferences);

    undoAction->setEnabled(false);
    redoAction->setEnabled(false);
    cutAction->setEnabled(false);
    copyAction->setEnabled(false);
    pasteAction->setEnabled(false);
    pasteDateAction->setEnabled(false);
    selectAllAction->setEnabled(false);
    findAction->setEnabled(false);
    findAllAction->setEnabled(false);
    findNextAction->setEnabled(false);
    findPreviousAction->setEnabled(false);

    connect(m_editor, &QTextEdit::undoAvailable, undoAction, &QAction::setEnabled);
    connect(m_editor, &QTextEdit::redoAvailable, redoAction, &QAction::setEnabled);
    connect(m_editor, &QTextEdit::copyAvailable, cutAction, &QAction::setEnabled);
    connect(m_editor, &QTextEdit::copyAvailable, copyAction, &QAction::setEnabled);
    connect(m_editor, &QTextEdit::textChanged, this, [=, this] { selectAllAction->setEnabled(!m_editor->document()->isEmpty()); });

    connect(m_findText, &FindText::navigationAvailableChanged, findNextAction, &QAction::setEnabled);
    connect(m_findText, &FindText::navigationAvailableChanged, findPreviousAction, &QAction::setEnabled);

    connect(this, &MainWindow::noteOpenChanged, findAllAction, &QAction::setEnabled);

    connect(this, &MainWindow::noteEditChanged, pasteAction, &QAction::setEnabled);
    connect(this, &MainWindow::noteEditChanged, pasteDateAction, &QAction::setEnabled);
    connect(this, &MainWindow::noteEditChanged, findAction, &QAction::setEnabled);

    auto eventsMenu = menuBar()->addMenu(tr("Events"));
    eventsMenu->addAction(tr("Birthdays..."), Qt::CTRL | Qt::Key_B, this, &MainWindow::openBirthdayTable);
    eventsMenu->addAction(tr("Reminders..."), Qt::CTRL | Qt::Key_R, this, &MainWindow::openReminderTable);
    eventsMenu->addAction(tr("Tasks..."), Qt::CTRL | Qt::Key_T, this, &MainWindow::openTaskTable);

    eventsMenu->menuAction()->setVisible(false);
    connect(this, &MainWindow::noteOpenChanged, eventsMenu->menuAction(), &QAction::setVisible);

    auto toolsMenu = menuBar()->addMenu(tr("Tools"));
    toolsMenu->addAction(tr("Password Generator..."), this, &MainWindow::openPasswordGenerator);

    auto helpMenu = menuBar()->addMenu(tr("Help"));
    helpMenu->addAction(tr("Open download page"), this, [] { QDesktopServices::openUrl(QUrl(Application::ReleasesUrl)); });
    helpMenu->addSeparator();
    helpMenu->addAction(tr("About %1...").arg(Application::Name), this, &MainWindow::openAbout);
}

void MainWindow::load(const QString& filePath) {
    if (filePath.isEmpty() || !QFile::exists(filePath)) return;

    try {
        m_database->open(filePath);
        m_outliner->build();
        setCurrentFile(filePath);
        m_recentFilesMenu->addPath(filePath);
        m_navigation->clear();

        if (m_fileSettings->birthdaysRemind() && m_database->isBirthdayToday()) {
            openBirthdayTable(true);
        }

        for (Id id : m_database->remindersToday()) {
            auto reminderEditor = new ReminderEditor(id, m_database, this);
            reminderEditor->show();
        }
    } catch (const Exception& e) {
        openErrorDialog(e.error());
    }
}

void MainWindow::setCurrentFile(const QString& filePath) {
    QString title = QApplication::applicationName();
    bool isFileOpened = !filePath.isEmpty();

    if (isFileOpened) {
        QFileInfo fi(filePath);
        title = fi.fileName() + " - " + title;
    }

    setWindowTitle(title);
    m_currentFile = filePath;

    emit noteOpenChanged(isFileOpened);
}

void MainWindow::openNote(Id id) {
    if (!id.isValid()) {
        closeNote();
        return;
    }

    m_outliner->setCurrentId(id);
    m_findText->reset();

    QString note = m_database->noteValue(id, Note::Field::Note).toString();
    m_editor->setNote(id, note);

    bool markdown = m_database->noteValue(id, Note::Field::Markdown).toInt();
    m_editor->setMode(markdown ? Editor::Mode::Markdown : Editor::Mode::Plain);

    int line = m_database->noteValue(id, Note::Field::Line).toInt();
    QTextCursor cursor = m_editor->textCursor();
    cursor.movePosition(QTextCursor::NextBlock, QTextCursor::MoveAnchor, line);
    m_editor->setTextCursor(cursor);

    emit noteEditChanged(true);
}

void MainWindow::closeNote() {
    m_editor->clearNote();
    m_navigation->clear();
    m_findText->reset();

    emit noteEditChanged(false);
}

void MainWindow::saveNote(Id id) {
    if (m_editor->document()->isModified()) {
        m_database->updateNoteValue(id, Note::Field::Note, m_editor->note());
    }

    m_database->updateNoteValue(id, Note::Field::Line, m_editor->textCursor().blockNumber());
    m_database->updateNoteValue(id, Note::Field::Markdown, m_editor->mode() == Editor::Mode::Markdown ? 1 : 0);
}

void MainWindow::openErrorDialog(const QString& message) {
    Application::critical(message, this);
}

QString MainWindow::dateFileName(const QString& name) {
    QDateTime dateTime = QDateTime::currentDateTime();
    QFileInfo fi(name);
    return fi.baseName() + "-" + dateTime.date().toString("yyyy-MM-dd") + "_" + dateTime.time().toString("HH-mm-ss") + "." + fi.completeSuffix();
}

void MainWindow::closeEvent(QCloseEvent* event) {
    writeSettings();
    event->accept();
}

void MainWindow::create() {
    QString fileName = QFileDialog::getSaveFileName(this, tr("New File"), "notes.db",
                                                    tr("All Files (*);;Database Files (*.db)"));

    if (fileName.isEmpty()) return;

    close();

    if (QFile::exists(fileName)) {
        if (!QFile::remove(fileName)) {
            openErrorDialog(tr("Error rewriting old file"));
        }
    }

    try {
        m_database->create(fileName);
        load(fileName);
    } catch (const Exception& e) {
        openErrorDialog(e.error());
    }
}

void MainWindow::open() {
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), QString(),
                                                    tr("All Files (*);;Database Files (*.db)"));
    if (!fileName.isEmpty()) {
        close();
        load(fileName);
    }
}

void MainWindow::save() {
    saveNote(m_editor->id());
    m_editor->document()->setModified(false);
}

void MainWindow::exportAll() {
    QFileInfo fi(m_currentFile);
    QString name = m_fileSettings->backupsDirectory() + "/" + dateFileName(fi.baseName() + ".zip");
    QString filePath = QFileDialog::getSaveFileName(this, tr("Export notes to ZIP archive"), name);

    if (!filePath.isEmpty()) {
        Exporter::exportAll(filePath, m_outliner, m_database, this);
    }
}

void MainWindow::backup() {
    QFileInfo fi(m_currentFile);
    QString name = m_fileSettings->backupsDirectory() + "/" + dateFileName(fi.fileName());

    QString backupFile = QFileDialog::getSaveFileName(this, tr("Create Backup"), name);

    if (!backupFile.isEmpty()) {
        QFile::copy(m_currentFile, backupFile);
    }
}

void MainWindow::close() {
    m_database->close();
    closeNote();
    m_outliner->clear();
    setCurrentFile();
}

void MainWindow::pasteDate() {
    m_editor->insertPlainText(QDate::currentDate().toString("dd.MM.yyyy"));
}

void MainWindow::findInAllNotes() {
    FindAllNotes findAllNotesDialog(m_database);

    if (findAllNotesDialog.exec() == QDialog::Accepted) {
        m_outliner->setCurrentId(findAllNotesDialog.noteId());
    }
}

void MainWindow::openPreferences() {
    Preferences preferences(m_fileSettings, this);

    if (preferences.exec() == QDialog::Accepted) {
        applyHotSettings();
    }
}

void MainWindow::openBirthdayTable(bool today) {
    auto birthdayTable = new BirthdayTable(m_database, m_fileSettings);

    if (today) {
        birthdayTable->showToday();
    }

    birthdayTable->show();
    birthdayTable->activateWindow();
}

void MainWindow::openTaskTable() {
    auto taskTable = new TaskTable(m_database, m_fileSettings);
    taskTable->show();
}

void MainWindow::openReminderTable() {
    auto reminderTable = new ReminderTable(m_database, m_fileSettings);
    reminderTable->show();
}

void MainWindow::openPasswordGenerator() {
    auto passwordGenerator = new PasswordGenerator(m_fileSettings);
    passwordGenerator->show();
}

void MainWindow::openAbout() {
    QMessageBox::about(this, tr("About %1").arg(Application::Name),
tr(R"(<h3>%1 %2</h3>
Outliner<br><br>
Based on Qt %3<br>
Build on %4 %5<br><br>
<a href=%6>%6</a><br><br>
Copyright © %7, Vladimir Zarypov)")
        .arg(Application::Name, Application::Version, QT_VERSION_STR,
        Application::BuildDate, Application::BuildTime, Application::Url, Application::Years));
}

void MainWindow::onEditorFocusLost() {
    Id lastId = m_editor->id();

    if (!lastId.isValid()) return;
    if (!m_database->isOpen()) return;

    saveNote(lastId);
}

void MainWindow::onGlobalActivated() {
    show();
    raise();
    activateWindow();
}
