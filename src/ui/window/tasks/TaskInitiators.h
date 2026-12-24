#pragma once
#include "ui/window/StandardWindow.h"

class QPushButton;
class QVBoxLayout;

class Database;
class TableWidget;

class TaskInitiators : public StandardWindow {
    Q_OBJECT
public:
    TaskInitiators(Database* database, Settings* settings);

protected:
    QString settingsGroup() const override;

private slots:
    void add();
    void edit();
    void deleteInitiator();

private:
    enum class Column {
        Id,
        Group,
        Name,
    };

    TableWidget* createTable();
    QVBoxLayout* createButtons();

    void load();

    Database* m_database = nullptr;

    TableWidget* m_table = nullptr;
    QPushButton* m_editButton = nullptr;
    QPushButton* m_deleteButton = nullptr;
};
