#pragma once
#include "ui/window/StandardWindow.h"

class QPushButton;
class QVBoxLayout;

class Database;
class Reminder;
class TableWidget;

class ReminderTable : public StandardWindow {
    Q_OBJECT
public:
    ReminderTable(Database* database, Settings* settings);

protected:
    QString settingsGroup() const override;

private slots:
    void add();
    void edit();
    void deleteRemind();

    void updateButtonsState();

private:
    enum class Column {
        Id,
        Name,
        Mode,
        Term,
        DaysLeft,
        Enabled,
    };

    TableWidget* createTable();
    QVBoxLayout* createButtons();

    void load();
    void addRow(const Reminder& reminder);

    Database* m_database = nullptr;

    TableWidget* m_table = nullptr;
    QPushButton* m_editButton = nullptr;
    QPushButton* m_deleteButton = nullptr;
};
