#include "Database.h"
#include "Migrator.h"
#include "DatabaseException.h"
#include <QFileInfo>
#include <QJsonArray>
#include <QSqlError>
#include <QSqlQuery>

constexpr auto BirthdayDateFormat = "yyyy-MM-dd";
constexpr auto ReminderDateFormat = "yyyy-MM-dd";
constexpr auto TaskDateFormat = "yyyy-MM-dd";

Database::Database(QObject* parent) : QObject(parent) {
    m_db = QSqlDatabase::addDatabase("QSQLITE");
}

Database::~Database() {
    close();
}

void Database::create(const QString& filepath) {
    qInfo().noquote() << "Create database:" << filepath;
    m_db.close();
    m_db.setDatabaseName(filepath);

    if (!m_db.open()) {
        throw DatabaseError(m_db.lastError());
    }
}

void Database::open(const QString& filepath) {
    qInfo().noquote() << "Open database:" << filepath;
    m_db.setDatabaseName(filepath);

    if (!m_db.open()) {
        throw DatabaseError(m_db.lastError());
    }

    Migrator migrator(this);
    migrator.run();
}

void Database::close() {
    if (m_db.isOpen()) {
        qInfo().noquote() << "Close database:" << m_db.databaseName();
        m_db.close();
    }
}

bool Database::isOpen() const {
    return m_db.isOpen();
}

QSqlQuery Database::exec(const QString& sql, const QVariantMap& params) const {
    QSqlQuery query;

    if (!query.prepare(sql)) {
        throw SqlQueryError(query);
    }

    for (auto [key, value] : params.asKeyValueRange()) {
        query.bindValue(":" + key, value);
    }

    if (!query.exec()) {
        throw SqlQueryError(query);
    }

    return query;
}

Id Database::insertNote(Id parentId, int pos, int depth, const QString& title) const {
    QVariantMap params = {
        { "parent_id", parentId.value() },
        { "pos", pos },
        { "depth", depth },
        { "title", title }
    };

    QSqlQuery query = exec("INSERT INTO notes (parent_id, pos, depth, title) VALUES (:parent_id, :pos, :depth, :title)", params);
    return query.lastInsertId().toLongLong();
}

void Database::removeNote(Id id) const {
    exec("DELETE FROM notes WHERE id = :id", { { "id", id.value() } });
}

Note Database::note(Id id) const {
    QSqlQuery query = exec("SELECT * FROM notes WHERE id = :id", { { "id", id.value() } });
    query.next();
    return queryToNote(query);
}

QList<Note> Database::notes() const {
    QList<Note> result;
    QSqlQuery query = exec("SELECT * FROM notes ORDER BY depth, pos");

    while (query.next()) {
        result.append(queryToNote(query));
    }

    return result;
}

void Database::updateNoteValue(Id id, Note::Field field, const QVariant& value) const {
    QVariantMap params = {
        { "id", id.value() },
        { "value", value },
    };

    QString updateDate = field == Note::Field::Note ? ", updated_at = datetime('now', 'localtime')" : "";
    exec(QString("UPDATE notes SET %1 = :value %2 WHERE id = :id").arg(Note::fieldName(field), updateDate), params);
}

QVariant Database::noteValue(Id id, Note::Field field) const {
    QSqlQuery query = exec(QString("SELECT %1 FROM notes WHERE id = :id").arg(Note::fieldName(field)), { { "id", id.value() } });
    return query.first() ? query.value(Note::fieldName(field)) : QVariant();
}

Id Database::insertBirthday(const Birthday& birthday) const {
    QVariantMap params = {
        { "date", birthday.date.toString(BirthdayDateFormat) },
        { "name", birthday.name }
    };

    QSqlQuery query = exec("INSERT INTO birthdays (date, name) VALUES (:date, :name)", params);
    return query.lastInsertId().toLongLong();
}

void Database::updateBirthday(const Birthday& birthday) const {
    QVariantMap params = {
        { "id", birthday.id.value() },
        { "date", birthday.date.toString(BirthdayDateFormat) },
        { "name", birthday.name }
    };

    exec("UPDATE birthdays SET date = :date, name = :name WHERE id = :id", params);
}

void Database::removeBirthday(Id id) const {
    exec("DELETE FROM birthdays WHERE id = :id", { { "id", id.value() } });
}

QList<Birthday> Database::birthdays(const QDate& date) const {
    QList<Birthday> result;
    QVariantMap params;
    QString where;

    if (!date.isNull()) {
        where = "WHERE strftime('%m-%d', date) = :date";
        params["date"] = date.toString("MM-dd");
    }

    QSqlQuery query = exec(QString("SELECT * FROM birthdays %1 ORDER BY strftime('%m-%d', date) ASC").arg(where), params);

    while (query.next()) {
        Birthday birthday;
        birthday.id = query.value("id").toInt();
        birthday.date = QDate::fromString(query.value("date").toString(), BirthdayDateFormat);
        birthday.name = query.value("name").toString();

        result.append(birthday);
    }

    return result;
}

bool Database::isBirthdayToday() const {
    QVariantMap params = {
        { "date", QDate::currentDate().toString("MM-dd") },
    };

    QSqlQuery query = exec("SELECT COUNT(*) FROM birthdays WHERE strftime('%m-%d', date) = :date", params);
    query.first();
    return query.value(0).toInt();
}

Id Database::insertReminder(const Reminder& reminder) const {
    QVariantMap params = {
        { "name", reminder.name },
        { "description", reminder.description },
        { "mode", int(reminder.mode) },
        { "term", reminder.term.toString(ReminderDateFormat) },
        { "dom", Reminder::daysToJson(reminder.daysOfMonth) },
        { "dow", Reminder::daysToJson(reminder.daysOfWeek) },
        { "enabled", reminder.enabled }
    };

    QSqlQuery query = exec("INSERT INTO reminders (name, description, mode, term, dom, dow, enabled) VALUES (:name, :description, :mode, :term, :dom, :dow, :enabled)", params);
    return query.lastInsertId().toLongLong();
}

void Database::updateReminder(const Reminder& reminder) const {
    QVariantMap params = {
        { "id", reminder.id.value() },
        { "name", reminder.name },
        { "description", reminder.description },
        { "mode", int(reminder.mode) },
        { "term", reminder.term.toString(ReminderDateFormat) },
        { "dom", Reminder::daysToJson(reminder.daysOfMonth) },
        { "dow", Reminder::daysToJson(reminder.daysOfWeek) },
        { "enabled", reminder.enabled }
    };

    exec("UPDATE reminders SET name = :name, description = :description, mode = :mode, term = :term, dom = :dom, dow = :dow, enabled = :enabled WHERE id = :id", params);
}

void Database::removeReminder(Id id) const {
    exec("DELETE FROM reminders WHERE id = :id", { { "id", id.value() } });
}

Reminder Database::reminder(Id id) const {
    QSqlQuery query = exec("SELECT * FROM reminders WHERE id = :id", { { "id", id.value() } });
    query.next();
    return queryToReminder(query);
}

const QList<Reminder> Database::reminders() const {
    QList<Reminder> result;

    QSqlQuery query = exec(QString("SELECT * FROM reminders"));

    while (query.next()) {
        result.append(queryToReminder(query));
    }

    return result;
}

const QSet<Id> Database::remindersToday() const {
    QSet<Id> result;

    for (const auto& reminder : reminders()) {
        if (!reminder.enabled) continue;

        QDate currentDate = QDate::currentDate();

        if (reminder.mode == Reminder::Mode::Once) {
            if (reminder.term <= currentDate) {
                result.insert(reminder.id);
            }
        } else {
            for (int day : reminder.daysOfMonth) {

                if (day == currentDate.day()) {
                    result.insert(reminder.id);
                }
            }

            for (int day : reminder.daysOfWeek) {
                if (day + 1 == currentDate.dayOfWeek()) {
                    result.insert(reminder.id);
                }
            }
        }
    }

    return result;
}

Id Database::insertTaskGroup(const QString& name) const {
    QVariantMap params = {
        { "name", name }
    };

    QSqlQuery query = exec("INSERT INTO task_groups (name) VALUES (:name)", params);
    return query.lastInsertId().toLongLong();
}

void Database::updateTaskGroup(const TaskGroup& taskGroup) const {
    QVariantMap params = {
        { "id", taskGroup.id.value() },
        { "name", taskGroup.name }
    };

    exec("UPDATE task_groups SET name = :name WHERE id = :id", params);
}

void Database::removeTaskGroup(Id id) const {
    exec("DELETE FROM task_groups WHERE id = :id", { { "id", id.value() } });
}

QList<TaskGroup> Database::taskGroups() const {
    QList<TaskGroup> result;

    QSqlQuery query = exec("SELECT * FROM task_groups");

    while (query.next()) {
        TaskGroup taskGroup;
        taskGroup.id = query.value("id").toInt();
        taskGroup.name = query.value("name").toString();

        result.append(taskGroup);
    }

    return result;
}

Id Database::insertTaskInitiator(const TaskInitiator& taskInititator) const {
    QVariantMap params = {
        { "group_id", taskInititator.groupId.value() },
        { "name", taskInititator.name }
    };

    QSqlQuery query = exec("INSERT INTO task_initiators (group_id, name) VALUES (:group_id, :name)", params);
    return query.lastInsertId().toLongLong();
}

void Database::updateTaskInitiator(const TaskInitiator& taskInitiator) const {
    QVariantMap params = {
        { "id", taskInitiator.id.value() },
        { "group_id", taskInitiator.groupId.value() },
        { "name", taskInitiator.name }
    };

    exec("UPDATE task_initiators SET group_id = :group_id, name = :name WHERE id = :id", params);
}

void Database::removeTaskInitiator(Id id) const {
    exec("DELETE FROM task_initiators WHERE id = :id", { { "id", id.value() } });
}

TaskInitiator Database::taskInitiator(Id id) const {
    QSqlQuery query = exec(
        "SELECT t.*, tg.name AS group_name "
        "FROM task_initiators AS t "
            "JOIN task_groups AS tg ON tg.id = t.group_id "
        "WHERE t.id = :id",
        { { "id", id.value() } });
    query.next();
    return queryToTaskInitiator(query);
}

QList<TaskInitiator> Database::taskInitiators() const {
    QList<TaskInitiator> result;

    QSqlQuery query = exec(
        "SELECT t.*, tg.name AS group_name "
        "FROM task_initiators AS t "
        "JOIN task_groups AS tg ON tg.id = t.group_id "
        "ORDER BY group_name, t.name"
    );

    while (query.next()) {
        result.append(queryToTaskInitiator(query));
    }

    return result;
}

Id Database::insertTask(const Task& task) const {
    QVariantMap params = {
        { "initiator_id", task.initiatorId.value() },
        { "date", task.date.toString(TaskDateFormat) },
        { "name", task.name },
        { "description", task.description },
        { "completed", task.completed }
    };

    QSqlQuery query = exec("INSERT INTO tasks (initiator_id, date, name, description, completed) VALUES (:initiator_id, :date, :name, :description, :completed)", params);
    return query.lastInsertId().toLongLong();
}

void Database::updateTask(const Task& task) const {
    QVariantMap params = {
        { "id", task.id.value() },
        { "initiator_id", task.initiatorId.value() },
        { "date", task.date.toString(TaskDateFormat) },
        { "name", task.name },
        { "description", task.description },
        { "completed", task.completed }
    };

    exec("UPDATE tasks SET initiator_id = :initiator_id, date = :date, name = :name, description = :description, completed = :completed WHERE id = :id", params);
}

void Database::removeTask(Id id) const {
    exec("DELETE FROM tasks WHERE id = :id", { { "id", id.value() } });
}

Task Database::task(Id id) const {
    QSqlQuery query = exec(
        "SELECT t.*, tg.id AS group_id, tg.name AS group_name, ti.name AS initiator "
        "FROM tasks AS t "
            "JOIN task_initiators AS ti ON ti.id = t.initiator_id "
            "JOIN task_groups AS tg ON tg.id = ti.group_id "
        "WHERE t.id = :id",
        { { "id", id.value() } });
    query.next();
    return queryToTask(query);
}

QList<Task> Database::tasks() const {
    QList<Task> result;

    QSqlQuery query = exec(
        "SELECT t.*, tg.id AS group_id, tg.name AS group_name, ti.name AS initiator "
        "FROM tasks AS t "
            "JOIN task_initiators AS ti ON ti.id = t.initiator_id "
            "JOIN task_groups AS tg ON tg.id = ti.group_id "
        "ORDER BY group_name, initiator, t.id"
    );

    while (query.next()) {
        result.append(queryToTask(query));
    }

    return result;
}

void Database::updateMetaValue(Meta::Field field, const QVariant& value) const {
    exec(QString("UPDATE meta SET %1 = :value").arg(Meta::fieldName(field)), { { "value", value } });
}

QVariant Database::metaValue(Meta::Field field) const {
    if (!m_db.tables().contains("meta")) {
        return {};
    }

    QSqlQuery query = exec(QString("SELECT %1 FROM meta").arg(Meta::fieldName(field)));
    return query.first() ? query.value(Meta::fieldName(field)) : QVariant();
}

QList<FindNote> Database::find(const QString& text) const {
    QSqlQuery query = exec("SELECT id, title, note FROM notes");
    QList<FindNote> result;

    while (query.next()) {
        Id id = query.value("id").toInt();
        QString title = query.value("title").toString();
        QString note = query.value("note").toString();

        if (title.contains(text, Qt::CaseInsensitive) || note.contains(text, Qt::CaseInsensitive)) {
            FindNote findNote;
            findNote.id = id;
            findNote.title = parentPath(id);

            result.append(findNote);
        }
    }

    return result;
}

QString Database::name() const {
    QFileInfo fi(m_db.databaseName());
    return fi.baseName();
}

Note Database::queryToNote(const QSqlQuery& query) const {
    Note result;
    result.id = query.value("id").toLongLong();
    result.parentId = query.value("parent_id").toInt();
    result.pos = query.value("pos").toInt();
    result.depth = query.value("depth").toInt();
    result.title = query.value("title").toString();
    result.note = query.value("note").toString();
    result.createdAt = query.value("created_at").toString();
    result.updatedAt = query.value("updated_at").toString();
    result.markdown = query.value("markdown").toInt();

    return result;
}

Reminder Database::queryToReminder(const QSqlQuery& query) const {
    Reminder result;
    result.id = query.value("id").toInt();
    result.name = query.value("name").toString();
    result.description = query.value("description").toString();
    result.mode = static_cast<Reminder::Mode>(query.value("mode").toInt());
    result.term = QDate::fromString(query.value("term").toString(), ReminderDateFormat);
    result.daysOfMonth = Reminder::jsonToDays(query.value("dom").toString());
    result.daysOfWeek = Reminder::jsonToDays(query.value("dow").toString());
    result.enabled = query.value("enabled").toBool();

    return result;
}

TaskInitiator Database::queryToTaskInitiator(const QSqlQuery& query) const {
    TaskInitiator result;
    result.id = query.value("id").toInt();
    result.groupId = query.value("group_id").toInt();
    result.groupName = query.value("group_name").toString();
    result.name = query.value("name").toString();

    return result;
}

Task Database::queryToTask(const QSqlQuery& query) const {
    Task result;
    result.id = query.value("id").toInt();
    result.groupId = query.value("group_id").toInt();
    result.initiatorId = query.value("initiator_id").toInt();
    result.groupName = query.value("group_name").toString();
    result.initiator = query.value("initiator").toString();
    result.date = QDate::fromString(query.value("date").toString(), TaskDateFormat);
    result.name = query.value("name").toString();
    result.description = query.value("description").toString();
    result.completed = query.value("completed").toBool();

    return result;
}

QString Database::parentPath(Id id) const {
    Id parentId = id;
    QStringList titles;

    while (parentId.isValid()) {
        QSqlQuery query = exec("SELECT title, parent_id FROM notes WHERE id = :id", { { "id", parentId.value() } });

        if (!query.next()) {
            break;
        }

        parentId = query.value("parent_id").toInt();
        titles.append(query.value("title").toString());
    }

    QString result;

    for (const auto& title : titles) {
        result.prepend(title + " > ");
    }

    result.chop(3);
    return result;
}
