#pragma once
#include "../StandardWindow.h"

class Database;

class Reminders : public StandardWindow {
    Q_OBJECT
public:
    Reminders(Database* database, Settings* settings);

protected:
    QString settingsGroup() const override;

private:
    Database* m_database = nullptr;
};
