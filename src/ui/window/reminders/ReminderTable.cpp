#include "ReminderTable.h"
#include "ReminderEditor.h"
#include "database/Database.h"
#include "ui/widget/TableWidget.h"
#include "core/Application.h"
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>
#include <QVBoxLayout>

class DaysLeftTableWidgetItem : public QTableWidgetItem {
public:
    explicit DaysLeftTableWidgetItem(const Reminder& reminder) {
        if (reminder.mode == Reminder::Mode::Once && reminder.term.isValid()) {
            int leftDays = QDate::currentDate().daysTo(reminder.term);
            setText(QString::number(leftDays));
            setData(Qt::UserRole, leftDays);
        }
    }

    bool operator<(const QTableWidgetItem& other) const override {
        if (!data(Qt::UserRole).isValid()) return true;
        if (!other.data(Qt::UserRole).isValid()) return false;
        return data(Qt::UserRole).toInt() < other.data(Qt::UserRole).toInt();
    }
};


ReminderTable::ReminderTable(Database* database, Settings* settings) : StandardWindow(settings), m_database(database) {
    setWindowTitle(tr("Reminders"));

    auto horizontalLayout = new QHBoxLayout;
    horizontalLayout->addWidget(createTable());
    horizontalLayout->addLayout(createButtons());

    setLayout(horizontalLayout);
    load();
}

QString ReminderTable::settingsGroup() const {
    return "Reminders";
}

void ReminderTable::add() {
    ReminderEditor reminderEditor({}, m_database, this);

    if (reminderEditor.exec() == QDialog::Accepted) {
        load();
    }
}

void ReminderTable::edit() {
    Id id = m_table->item(m_table->currentRow(), int(Column::Id))->text().toInt();
    ReminderEditor reminderEditor(id, m_database, this);

    if (reminderEditor.exec() == QDialog::Accepted) {
        load();
    }
}

void ReminderTable::deleteRemind() {
    if (QMessageBox::question(this, Application::Name, tr("Are you want to delete reminder?")) != QMessageBox::Yes) {
        return;
    }

    int row = m_table->currentRow();
    Id id = m_table->item(row, int(Column::Id))->text().toInt();

    m_database->deleteReminder(id);
    m_table->removeRow(row);

    m_table->setCurrentCell(-1, 0);
}

void ReminderTable::updateButtonsState() {
    const bool isRowSelected = m_table->currentRow() >= 0;
    m_editButton->setEnabled(isRowSelected);
    m_deleteButton->setEnabled(isRowSelected);
}

TableWidget* ReminderTable::createTable() {
    QStringList labels = { tr("ID"), tr("Name"), tr("Mode"), tr("Term"), tr("Days left"), tr("Enabled") };
    m_table = new TableWidget(labels);
    m_table->horizontalHeader()->setSectionResizeMode(int(Column::Name), QHeaderView::ResizeMode::Stretch);

    connect(m_table, &QTableWidget::currentCellChanged, this, &ReminderTable::updateButtonsState);
    connect(m_table, &QTableWidget::doubleClicked, this, &ReminderTable::edit);

    return m_table;
}

QVBoxLayout* ReminderTable::createButtons() {
    auto addButton = new QPushButton(tr("Add..."));
    connect(addButton, &QPushButton::clicked, this, &ReminderTable::add);

    m_editButton = new QPushButton(tr("Edit..."));
    m_editButton->setEnabled(false);
    connect(m_editButton, &QPushButton::clicked, this, &ReminderTable::edit);

    m_deleteButton = new QPushButton(tr("Delete..."));
    m_deleteButton->setEnabled(false);
    connect(m_deleteButton, &QPushButton::clicked, this, &ReminderTable::deleteRemind);

    auto buttonLayout = new QVBoxLayout;
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addStretch();

    return buttonLayout;
}

void ReminderTable::load() {
    m_table->setRowCount(0);
    m_table->setSortingEnabled(false);

    const auto reminders = m_database->reminders();

    for (const auto& reminder : reminders) {
        addRow(reminder);
    }

    m_table->setSortingEnabled(true);
    m_table->sortByColumn(int(Column::Id), Qt::AscendingOrder);
    m_table->selectRow(0);
}

void ReminderTable::addRow(const Reminder& reminder) {
    m_table->insertRow(m_table->rowCount());
    const int lastRowIndex = m_table->rowCount() - 1;

    m_table->setItem(lastRowIndex, int(Column::Id), new IdTableWidgetItem(reminder.id));
    m_table->setItem(lastRowIndex, int(Column::Name), new QTableWidgetItem(reminder.name));
    m_table->setItem(lastRowIndex, int(Column::Mode), new QTableWidgetItem(Reminder::modeToString(reminder.mode)));
    m_table->setItem(lastRowIndex, int(Column::Term), new DateTableWidgetItem(reminder.mode == Reminder::Mode::Once ? reminder.term : QDate()));
    m_table->setItem(lastRowIndex, int(Column::DaysLeft), new DaysLeftTableWidgetItem(reminder));
    m_table->setItem(lastRowIndex, int(Column::Enabled), new BoolTableWidgetItem(reminder.enabled));
}
