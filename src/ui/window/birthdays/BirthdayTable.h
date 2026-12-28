#pragma once
#include "../StandardWindow.h"
#include <QStyledItemDelegate>

class QTableWidgetItem;
class QPushButton;
class QVBoxLayout;
class QCheckBox;

class Database;
class Birthday;
class TableWidget;

class DateDelegate : public QStyledItemDelegate {
public:
    DateDelegate(QObject* parent = nullptr);

    QWidget* createEditor(QWidget* parent, const QStyleOptionViewItem& option, const QModelIndex& index) const override;
    void setEditorData(QWidget* editor, const QModelIndex& index) const override;
    void setModelData(QWidget* editor, QAbstractItemModel* model, const QModelIndex& index) const override;
    void updateEditorGeometry(QWidget* editor, const QStyleOptionViewItem& option, const QModelIndex& index) const override;
};

class BirthdayTable : public StandardWindow {
    Q_OBJECT
public:
    BirthdayTable(Database* database, Settings* settings);
    void showToday();

protected:
    QString settingsGroup() const override;

private slots:
    void add();
    void edit();
    void deleteBirthday();

    void load();
    void updateButtonsState();
    void onCellChanged(int row, int column);

private:
    enum class Column {
        Id,
        Date,
        Name,
        Age,
        DaysLeft,
    };

    void addRow(const Birthday& birthday);
    int age(const QDate& birthday);

    TableWidget* createTable();
    QVBoxLayout* createButtons();

    int daysToBirthday(const QDate& date) const;

    Database* m_database = nullptr;

    TableWidget* m_table = nullptr;
    QPushButton* m_editButton = nullptr;
    QPushButton* m_deleteButton = nullptr;

    QCheckBox* m_todayCheckBox = nullptr;
};
