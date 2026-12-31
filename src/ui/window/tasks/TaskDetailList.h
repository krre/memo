#pragma once
#include "TaskTypes.h"
#include "ui/window/StandardWindow.h"
#include "core/Id.h"

class QListWidget;

class Database;

class TaskDetailList : public StandardWindow {
    Q_OBJECT
public:
    TaskDetailList(Id groupId, Id initiatorId, CompletedFilter completedFilter, Database* database, Settings* settings);

protected:
    QString settingsGroup() const override;
};
