#pragma once
#include "../StandardWindow.h"

class QTableWidget;
class QPushButton;
class QVBoxLayout;

class Database;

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

    void openTags();

private:
    enum class Column {
        Id,
        Date,
        Initiator,
        Name,
    };

    QTableWidget* createTable();
    QVBoxLayout* createButtons();

    Database* m_database = nullptr;

    QTableWidget* m_table = nullptr;
    QPushButton* m_editButton = nullptr;
    QPushButton* m_deleteButton = nullptr;
};
