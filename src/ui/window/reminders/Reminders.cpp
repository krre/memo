#include "Reminders.h"
#include "ReminderEditor.h"
#include "database/Database.h"
#include "ui/widget/TableWidget.h"
#include "core/Application.h"
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>
#include <QVBoxLayout>

class IdTableWidgetItem : public QTableWidgetItem {
public:
    explicit IdTableWidgetItem(const Reminder& reminder) {
        int id = reminder.id.value();
        setText(QString::number(id));
        setData(Qt::UserRole, id);
    }

    bool operator<(const QTableWidgetItem& other) const override {
        return data(Qt::UserRole).toInt() < other.data(Qt::UserRole).toInt();
    }
};

class TermTableWidgetItem : public QTableWidgetItem {
public:
    explicit TermTableWidgetItem(const Reminder& reminder) {
        if (reminder.mode == Reminder::Mode::Once && reminder.term.isValid()) {
            setText(reminder.term.toString(Reminder::TermFormat));
            setData(Qt::UserRole, reminder.term);
        }
    }

    bool operator<(const QTableWidgetItem& other) const override {
        return data(Qt::UserRole).toDate() < other.data(Qt::UserRole).toDate();
    }
};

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


Reminders::Reminders(Database* database, Settings* settings) : StandardWindow(settings), m_database(database) {
    setWindowTitle(tr("Reminders"));

    auto horizontalLayout = new QHBoxLayout;
    horizontalLayout->addWidget(createTable());
    horizontalLayout->addLayout(createButtons());

    setLayout(horizontalLayout);
    load();
}

QString Reminders::settingsGroup() const {
    return "Reminders";
}

void Reminders::add() {
    ReminderEditor reminderEditor({}, m_database, this);

    if (reminderEditor.exec() == QDialog::Accepted) {
        load();
    }
}

void Reminders::edit() {
    Id id = m_table->item(m_table->currentRow(), int(Column::Id))->text().toInt();
    ReminderEditor reminderEditor(id, m_database, this);

    if (reminderEditor.exec() == QDialog::Accepted) {
        load();
    }
}

void Reminders::deleteRemind() {
    if (QMessageBox::question(this, Application::Name, tr("Are you want to delete reminder?")) != QMessageBox::Yes) {
        return;
    }

    int row = m_table->currentRow();
    Id id = m_table->item(row, int(Column::Id))->text().toInt();

    m_database->removeReminder(id);
    m_table->removeRow(row);

    m_table->setCurrentCell(-1, 0);
}

void Reminders::updateButtonsState() {
    const bool isRowSelected = m_table->currentRow() >= 0;
    m_editButton->setEnabled(isRowSelected);
    m_deleteButton->setEnabled(isRowSelected);
}

TableWidget* Reminders::createTable() {
    QStringList labels = { tr("ID"), tr("Name"), tr("Mode"), tr("Term"), tr("Days left"), tr("Enabled") };
    m_table = new TableWidget(labels);
    m_table->horizontalHeader()->setSectionResizeMode(int(Column::Name), QHeaderView::ResizeMode::Stretch);

    connect(m_table, &QTableWidget::currentCellChanged, this, &Reminders::updateButtonsState);
    connect(m_table, &QTableWidget::doubleClicked, this, &Reminders::edit);

    return m_table;
}

QVBoxLayout* Reminders::createButtons() {
    auto addButton = new QPushButton(tr("Add..."));
    connect(addButton, &QPushButton::clicked, this, &Reminders::add);

    m_editButton = new QPushButton(tr("Edit..."));
    m_editButton->setEnabled(false);
    connect(m_editButton, &QPushButton::clicked, this, &Reminders::edit);

    m_deleteButton = new QPushButton(tr("Delete..."));
    m_deleteButton->setEnabled(false);
    connect(m_deleteButton, &QPushButton::clicked, this, &Reminders::deleteRemind);

    auto buttonLayout = new QVBoxLayout;
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addStretch();

    return buttonLayout;
}

void Reminders::load() {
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

void Reminders::addRow(const Reminder& reminder) {
    m_table->insertRow(m_table->rowCount());
    const int lastRowIndex = m_table->rowCount() - 1;

    m_table->setItem(lastRowIndex, int(Column::Id), new IdTableWidgetItem(reminder));
    m_table->setItem(lastRowIndex, int(Column::Name), new QTableWidgetItem(reminder.name));
    m_table->setItem(lastRowIndex, int(Column::Mode), new QTableWidgetItem(Reminder::modeToString(reminder.mode)));
    m_table->setItem(lastRowIndex, int(Column::Term), new TermTableWidgetItem(reminder));
    m_table->setItem(lastRowIndex, int(Column::DaysLeft), new DaysLeftTableWidgetItem(reminder));
    m_table->setItem(lastRowIndex, int(Column::Enabled), new QTableWidgetItem(reminder.enabled ? tr("Yes") : tr("No")));
}
