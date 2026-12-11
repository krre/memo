#include "Reminders.h"
#include "ReminderEditor.h"
#include "database/Database.h"
#include "core/Application.h"
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QVBoxLayout>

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

QTableWidget* Reminders::createTable() {
    QStringList labels = { "Id", tr("Name"), tr("Mode"), tr("Term"), tr("Days left"), tr("Enabled") };
    m_table = new QTableWidget(0, labels.count());
    m_table->setHorizontalHeaderLabels(labels);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setColumnHidden(int(Column::Id), true);

    m_table->horizontalHeader()->setSectionResizeMode(int(Column::Name), QHeaderView::ResizeMode::Stretch);
    m_table->horizontalHeader()->setHighlightSections(false);

    connect(m_table, &QTableWidget::currentCellChanged, this, &Reminders::updateButtonsState);
    connect(m_table, &QTableWidget::doubleClicked, this, &Reminders::edit);

    connect(m_table->selectionModel(), &QItemSelectionModel::selectionChanged, this, [this] {
        if (m_table->selectionModel()->selectedRows().isEmpty())
            m_table->setCurrentItem(nullptr);
    });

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
    const auto reminders = m_database->reminders();

    for (const auto& reminder : reminders) {
        addRow(reminder);
    }

    m_table->selectRow(0);
}

void Reminders::addRow(const Reminder& reminder) {
    m_table->insertRow(m_table->rowCount());
    const int lastRowIndex = m_table->rowCount() - 1;

    auto idItem = new QTableWidgetItem(reminder.id.toString());
    m_table->setItem(lastRowIndex, int(Column::Id), idItem);

    auto nameItem = new QTableWidgetItem(reminder.name);
    m_table->setItem(lastRowIndex, int(Column::Name), nameItem);

    auto modeItem = new QTableWidgetItem(Reminder::modeToString(reminder.mode));
    m_table->setItem(lastRowIndex, int(Column::Mode), modeItem);

    auto termItem = new QTableWidgetItem(reminder.mode == Reminder::Mode::Once ? reminder.term.toString("dd.MM.yyyy") : "");
    m_table->setItem(lastRowIndex, int(Column::Term), termItem);

    auto daysLeftItem = new QTableWidgetItem(reminder.mode == Reminder::Mode::Once ? QString::number(QDate::currentDate().daysTo(reminder.term)) : "");
    m_table->setItem(lastRowIndex, int(Column::DaysLeft), daysLeftItem);

    auto enabledItem = new QTableWidgetItem(reminder.enabled ? tr("Yes") : tr("No"));
    m_table->setItem(lastRowIndex, int(Column::Enabled), enabledItem);
}
