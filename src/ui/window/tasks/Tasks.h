#pragma once
#include "ui/window/StandardWindow.h"

class QPushButton;
class QVBoxLayout;

class Database;
class TableWidget;
class Task;

class Tasks : public StandardWindow {
    Q_OBJECT
public:
    Tasks(Database* database, Settings* settings);

protected:
    QString settingsGroup() const override;

private slots:
    void add();
    void edit();
    void deleteTask();

    void openGroups();
    void openInitiators();

    void updateButtonsState();

private:
    enum class Column {
        Id,
        Date,
        Group,
        Initiator,
        Name,
        Completed
    };

    TableWidget* createTable();
    QVBoxLayout* createButtons();

    void load();
    void addRow(const Task& task);

    Database* m_database = nullptr;

    TableWidget* m_table = nullptr;
    QPushButton* m_editButton = nullptr;
    QPushButton* m_deleteButton = nullptr;
};
