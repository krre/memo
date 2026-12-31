#pragma once
#include "ui/window/StandardWindow.h"

class Database;

class TaskDetailList : public StandardWindow {
    Q_OBJECT
public:
    TaskDetailList(Database* database, Settings* settings);

protected:
    QString settingsGroup() const override;
};
