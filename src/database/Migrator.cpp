#include "Migrator.h"
#include "Database.h"
#include <QSqlQuery>

#define MIGRATION(ver) \
    m_migrations.append({ ver, [this] { migration##ver(); } })

Migrator::Migrator(Database* db) : m_db(db) {
    MIGRATION(20190216);
    MIGRATION(20191214);
    MIGRATION(20231209);
    MIGRATION(20241024);
    MIGRATION(20261205);
    MIGRATION(20261223);
}

void Migrator::run() const {
    const int dbVersion = m_db->metaValue(Meta::Field::Version).toInt();
    const int latestVersion = m_migrations.last().version;

    if (dbVersion >= latestVersion) return;

    // Backward compatibility
    if (dbVersion == 4) {
        setVersion(latestVersion);
        return;
    }

    for (const auto& migration: m_migrations) {
        if (migration.version <= dbVersion) continue;

        qInfo() << "Run database migration:" << migration.version;
        migration.fn();
        setVersion(migration.version);
    }
}

void Migrator::setVersion(int version) const {
    m_db->updateMetaValue(Meta::Field::Version, version);
}

void Migrator::migration20190216() const {
    m_db->exec(R"(
        CREATE TABLE notes(
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            parent_id INTEGER,
            pos INTEGER,
            depth INTEGER,
            title TEXT,
            note TEXT,
            created_at TIMESTAMP DEFAULT (datetime('now', 'localtime')),
            updated_at TIMESTAMP DEFAULT (datetime('now', 'localtime'))
        ))"
    );

    m_db->exec(R"(
        CREATE TABLE meta(
            version INTEGER,
            selected_id INTEGER
        ))"
    );

    m_db->exec("INSERT INTO meta (version, selected_id) VALUES (1, 0)");
}

void Migrator::migration20191214() const {
    m_db->exec("ALTER TABLE notes ADD COLUMN line INTEGER");
}

void Migrator::migration20231209() const {
    m_db->exec(R"(
        CREATE TABLE birthdays(
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            date DATE,
            name TEXT
        ))"
    );
}

void Migrator::migration20241024() const {
    m_db->exec("ALTER TABLE notes ADD COLUMN markdown BOOLEAN NOT NULL DEFAULT 0");
}

void Migrator::migration20261205() const {
    m_db->exec(R"(
        CREATE TABLE reminders(
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT,
            description TEXT,
            mode INTEGER NOT NULL DEFAULT 0,
            term TIMESTAMP,
            dom TEXT,
            dow TEXT,
            enabled BOOLEAN NOT NULL DEFAULT 1
        ))"
    );
}

void Migrator::migration20261223() const {
    m_db->exec(R"(
        CREATE TABLE task_groups(
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL
        ))"
    );

    m_db->exec(R"(
        CREATE TABLE task_initiators(
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            group_id INTEGER NOT NULL REFERENCES task_groups(id) ON DELETE CASCADE,
            name TEXT NOT NULL
        ))"
    );

    m_db->exec(R"(
        CREATE TABLE tasks(
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            initiator_id INTEGER NOT NULL REFERENCES task_initiators(id) ON DELETE CASCADE,
            date DATE NOT NULL,
            name TEXT NOT NULL,
            description TEXT,
            completed BOOLEAN NOT NULL DEFAULT 0
        ))"
    );
}
