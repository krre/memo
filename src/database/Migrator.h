#pragma once
#include <QList>

class Database;

class Migrator {
public:
    Migrator(Database* db);
    void run() const;

private:
    struct Migration {
        int version;
        std::function<void()> fn;
    };

    void setVersion(int version) const;

    void migration20190216() const;
    void migration20191214() const;
    void migration20231209() const;
    void migration20241024() const;
    void migration20261205() const;
    void migration20261223() const;

    Database* m_db = nullptr;
    QList<Migration> m_migrations;
};
