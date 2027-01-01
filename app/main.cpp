#include <core/Application.h>
#include <ui/MainWindow.h>
#include <QMessageBox>
#include <QSystemTrayIcon>

int main(int argc, char* argv[]) {
    Application app(argc, argv);

    if (!QSystemTrayIcon::isSystemTrayAvailable()) {
        Application::critical(QObject::tr("Absent any system tray on this system"), nullptr);
        return EXIT_FAILURE;
    }

    MainWindow window;

    return app.exec();
}
