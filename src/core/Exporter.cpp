#include "Exporter.h"
#include "Exception.h"
#include "database/Database.h"
#include "ui/outliner/Outliner.h"
#include "ui/window/Birthdays.h"
#include "core/Application.h"
#include <QtCore/private/qzipwriter_p.h>
#include <QFileInfo>
#include <QMessageBox>
#include <QDir>
#include <QDirIterator>

void Exporter::exportAll(const QString& filePath, Outliner* outliner, Database* database, QWidget* parent) {
    QFileInfo fi(filePath);
    QString dirPath = fi.absolutePath() + "/" + fi.baseName();

    auto sg = qScopeGuard([=] {
        QDir dir(dirPath);
        dir.removeRecursively();
    });

    int count = outliner->exportNote(0, dirPath + "/notes");

    exportBirthdays(dirPath, database);
    exportReminders(dirPath, database);
    exportTasks(dirPath, database);

    compressDir(dirPath);

    QMessageBox::information(parent, Application::Name, tr("Export finished. Count of notes: %1").arg(count));
}

void Exporter::exportBirthdays(const QString& dirPath, Database* database) {
    QString filename = dirPath + "/birthdays.txt";
    QFile file(filename);

    if (!file.open(QIODevice::ReadWrite)) return;

    QTextStream stream(&file);
    const auto birthdays = database->birthdays();

    for (const auto& birthday : birthdays) {
        stream << birthday.date.toString(Birthday::DateFormat) << " | " << birthday.name << "\n";
    }
}

void Exporter::exportReminders(const QString& dirPath, Database* database) {
    QString filename = dirPath + "/reminders.txt";
    QFile file(filename);

    if (!file.open(QIODevice::ReadWrite)) return;

    QTextStream stream(&file);
    stream.setPadChar(' ');
    const auto reminders = database->reminders();

    for (const auto& reminder : reminders) {
        stream << reminder.name << " | "
               << Reminder::modeToString(reminder.mode) << " | "
               << reminder.term.toString(Reminder::TermFormat) << " | "
               << Reminder::daysToJson(reminder.daysOfMonth) << " | "
               << Reminder::daysToJson(reminder.daysOfWeek) << " | "
               << (reminder.enabled ? "true" : "false") << " | "
               << "\n";
    }
}

void Exporter::exportTasks(const QString& dirPath, Database* database) {
    QString filename = dirPath + "/tasks.txt";
    QFile file(filename);

    if (!file.open(QIODevice::ReadWrite)) return;

    QTextStream stream(&file);
    stream.setPadChar(' ');
    const auto tasks = database->tasks();

    for (const auto& task : tasks) {
        stream << task.date.toString(Task::DateFormat) << " | "
               << task.groupName << " | "
               << task.initiator << " | "
               << task.name << " | "
               << task.description << " | "
               << (task.completed ? "true" : "false") << " | "
               << "\n";
    }
}

void Exporter::compressDir(const QString& dirPath) {
    QZipWriter zipWriter(dirPath + ".zip");

    switch (zipWriter.status()) {
        case QZipWriter::FileWriteError: throw Exception("Write file error");
        case QZipWriter::FileOpenError: throw Exception("Open file error");
        case QZipWriter::FilePermissionsError: throw Exception("Permissions file error");
        case QZipWriter::FileError: throw Exception("File error");
        case QZipWriter::NoError: break;
    }

    zipWriter.setCompressionPolicy(QZipWriter::AutoCompress);
    zipWriter.setCreationPermissions(QFile::permissions(dirPath));

    QFileInfo fi(dirPath);
    zipWriter.addDirectory(fi.fileName());

    QDirIterator it(dirPath, QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot, QDirIterator::Subdirectories);

    while (it.hasNext()) {
        QString absoluteFilePath = it.next();
        QString relativeFilePath = fi.fileName() + QString(absoluteFilePath).remove(dirPath);

        if (it.fileInfo().isDir()) {
            zipWriter.setCreationPermissions(QFile::permissions(absoluteFilePath));
            zipWriter.addDirectory(relativeFilePath);
        } else if (it.fileInfo().isFile()) {
            QFile file(absoluteFilePath);
            if (!file.open(QIODevice::ReadOnly)) continue;

            QByteArray data = file.readAll();

            if (!data.isEmpty()) {
                zipWriter.setCreationPermissions(QFile::permissions(absoluteFilePath));
                zipWriter.addFile(relativeFilePath, data);
            }
        }
    }

    zipWriter.close();
}
