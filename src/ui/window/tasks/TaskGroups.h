#pragma once
#include "ui/window/StandardWindow.h"

class QVBoxLayout;
class QPushButton;

class Database;
class TableWidget;
class TaskGroup;

class TaskGroups : public StandardWindow {
    Q_OBJECT
public:
    TaskGroups(Database* database, Settings* settings);

protected:
    QString settingsGroup() const override;

private slots:
    void add();
    void edit();
    void deleteGroup();

    void load();
    void updateButtonsState();
    void onCellChanged(int row, int column);

private:
    enum class Column {
        Id,
        Name,
    };

    TableWidget* createTable();
    QVBoxLayout* createButtons();

    void addRow(const TaskGroup& group);

    Database* m_database = nullptr;
    TableWidget* m_table = nullptr;

    QPushButton* m_editButton = nullptr;
    QPushButton* m_deleteButton = nullptr;
};
