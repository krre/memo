#include "Application.h"
#include "core/MessageHandler.h"
#include "settings/FileSettings.h"
#include <QIcon>
#include <QTranslator>
#include <QLibraryInfo>
#include <QSettings>

Application::Application(int& argc, char* argv[]) : QApplication(argc, argv) {
#ifdef QT_DEBUG
    setOrganizationName(QString(Application::Organization) + ".dev");
#else
    setOrganizationName(Application::Organization);
#endif

    setApplicationName(Application::Name);
    setWindowIcon(QIcon(":/assets/logo/logo.png"));
    setQuitOnLastWindowClosed(false);

#ifdef Q_OS_WIN
    QSettings::setDefaultFormat(QSettings::IniFormat);
#endif

    qInstallMessageHandler(messageHandler);

    FileSettings settings;
    QLocale::setDefault(QLocale(settings.applicationLanguage().isEmpty() ? QLocale::system() : QLocale(settings.applicationLanguage())));

    installTranslators();
}

QMessageBox::StandardButton Application::critical(const QString& text, QWidget* parent) {
    return QMessageBox::critical(parent, Name, text);
}

QMessageBox::StandardButton Application::information(const QString& text, QWidget* parent) {
    return QMessageBox::information(parent, Name, text);
}

QMessageBox::StandardButton Application::question(const QString& text, QWidget* parent) {
    return QMessageBox::question(parent, Name, text);
}

QMessageBox::StandardButton Application::warning(const QString& text, QWidget* parent) {
    return QMessageBox::warning(parent, Name, text);
}

QMessageBox::StandardButton Application::deleteTaskQuestion(QWidget* parent) {
    return question(QObject::tr("Are you want to delete task?"), parent);
}

void Application::installTranslators() {
    auto qtTranslator = new QTranslator(this);

    if (qtTranslator->load(QLocale(), "qt", "_", QLibraryInfo::path(QLibraryInfo::TranslationsPath))) {
        installTranslator(qtTranslator);
    }

    auto qtbaseTranslator = new QTranslator(this);

    if (qtbaseTranslator->load(QLocale(), "qtbase", "_", QLibraryInfo::path(QLibraryInfo::TranslationsPath))) {
        installTranslator(qtbaseTranslator);
    }

    auto appTranslator = new QTranslator(this);

    if (appTranslator->load(QLocale(), PROJECT_NAME, "_", ":/i18n")) {
        installTranslator(appTranslator);
    }
}
