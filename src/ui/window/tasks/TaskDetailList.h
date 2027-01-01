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

signals:
    void dataChanged();

protected:
    QString settingsGroup() const override;

private slots:
    void onCustomContextMenu(const QPoint& point);

    void editTask();
    void deleteTask();

private:
    void load();
    Id currentId() const;

    Id m_groupId = 0;
    Id m_initiatorId = 0;
    CompletedFilter m_completedFilter;
    Database* m_database = nullptr;
    QListWidget* m_listWidget = nullptr;
};
