#pragma once
#include "ui/window/StandardWindow.h"
#include "core/Id.h"

class QPushButton;
class QComboBox;

class QVBoxLayout;
class QHBoxLayout;

class Database;
class TableWidget;
class Task;

class TaskTable : public StandardWindow {
    Q_OBJECT
public:
    TaskTable(Database* database, Settings* settings);

protected:
    QString settingsGroup() const override;

private slots:
    void add();
    void edit();
    void deleteTask();

    void openGroupTable();
    void openInitiatorTable();
    void openDetail();

    void updateButtonsState();

    void loadInitiators(int groupIndex);
    void loadTasks(int initiatorIndex);

private:
    enum class Column {
        Id,
        Date,
        Group,
        Initiator,
        Name,
        Completed
    };

    enum class CompletedFilter {
        All,
        Uncompleted,
        Completed
    };

    QHBoxLayout* createFilters();
    TableWidget* createTable();
    QVBoxLayout* createButtons();

    void addRow(const Task& task);

    Database* m_database = nullptr;

    QComboBox* m_groupComboBox = nullptr;
    QComboBox* m_initiatorComboBox = nullptr;
    QComboBox* m_completedTaskComboBox = nullptr;

    TableWidget* m_table = nullptr;

    QPushButton* m_editButton = nullptr;
    QPushButton* m_deleteButton = nullptr;
};
