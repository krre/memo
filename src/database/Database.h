#pragma once
#include "core/Model.h"
#include <QVariantMap>
#include <QSqlDatabase>

class Database : public QObject {
public:
    Database(QObject* parent = nullptr);
    ~Database() override;

    void create(const QString& filepath);
    void open(const QString& filepath);
    void close();
    bool isOpen() const;

    QSqlQuery exec(const QString& sql, const QVariantMap& params = QVariantMap()) const;

    Id insertNote(Id parentId, int pos, int depth, const QString& title) const;
    void removeNote(Id id) const;
    Note note(Id id) const;
    QList<Note> notes() const;

    void updateNoteValue(Id id, Note::Field field, const QVariant& value) const;
    QVariant noteValue(Id id, Note::Field field) const;

    Id insertBirthday(const Birthday& birthday) const;
    void updateBirthday(const Birthday& birthday) const;
    void removeBirthday(Id id) const;
    QList<Birthday> birthdays(const QDate& date = QDate()) const;
    bool isBirthdayToday() const;

    Id insertReminder(const Reminder& reminder) const;
    void updateReminder(const Reminder& reminder) const;
    void removeReminder(Id id) const;
    Reminder reminder(Id id) const;
    const QList<Reminder> reminders() const;
    const QSet<Id> remindersToday() const;

    Id insertTaskGroup(const QString& name) const;
    void updateTaskGroup(const TaskGroup& taskGroup) const;
    void removeTaskGroup(Id id) const;
    QList<TaskGroup> taskGroups() const;

    Id insertTaskInitiator(const TaskInitiator& taskInititator) const;
    void updateTaskInitiator(const TaskInitiator& taskInitiator) const;
    void removeTaskInitiator(Id id) const;
    TaskInitiator taskInitiator(Id id) const;
    QList<TaskInitiator> taskInitiators() const;

    Id insertTask(const Task& task) const;
    void updateTask(const Task& task) const;
    void removeTask(Id id) const;
    Task task(Id id) const;
    QList<Task> tasks() const;

    void updateMetaValue(Meta::Field field, const QVariant& value) const;
    QVariant metaValue(Meta::Field field) const;

    QList<FindNote> find(const QString& text) const;

    QString name() const;

private:
    Note queryToNote(const QSqlQuery& query) const;
    Reminder queryToReminder(const QSqlQuery& query) const;
    TaskInitiator queryToTaskInitiator(const QSqlQuery& query) const;
    Task queryToTask(const QSqlQuery& query) const;

    QString parentPath(Id id) const;

    QSqlDatabase m_db;
};
