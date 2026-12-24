#pragma once
#include "ui/window/StandardWindow.h"

class Database;

class TaskInitiators : public StandardWindow {
    Q_OBJECT
public:
    TaskInitiators(Database* database, Settings* settings);

protected:
    QString settingsGroup() const override;

private:
    Database* m_database = nullptr;
};
