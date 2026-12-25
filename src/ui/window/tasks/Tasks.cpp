#include "Tasks.h"
#include "TaskEditor.h"
#include "TaskGroups.h"
#include "TaskInitiators.h"
#include "ui/widget/TableWidget.h"
#include "database/Database.h"
#include "core/Application.h"
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>
#include <QVBoxLayout>

Tasks::Tasks(Database* database, Settings* settings) : StandardWindow(settings), m_database(database) {
    setWindowTitle(tr("Tasks"));

    auto horizontalLayout = new QHBoxLayout;
    horizontalLayout->addWidget(createTable());
    horizontalLayout->addLayout(createButtons());

    setLayout(horizontalLayout);
    load();
}

QString Tasks::settingsGroup() const {
    return "Tasks";
}

void Tasks::add() {
    TaskEditor taskEditor({}, m_database, this);

    if (taskEditor.exec() == QDialog::Accepted) {
        load();
    }
}

void Tasks::edit() {
    Id id = m_table->item(m_table->currentRow(), int(Column::Id))->text().toInt();
    TaskEditor taskEditor(id, m_database, this);

    if (taskEditor.exec() == QDialog::Accepted) {
        load();
    }
}

void Tasks::deleteTask() {
    if (QMessageBox::question(this, Application::Name, tr("Are you want to delete task?")) != QMessageBox::Yes) {
        return;
    }

    int row = m_table->currentRow();
    Id id = m_table->item(row, int(Column::Id))->text().toInt();

    // m_database->removeTask(id);
    m_table->removeRow(row);

    m_table->setCurrentCell(-1, 0);
}

void Tasks::openGroups() {
    auto groups = new TaskGroups(m_database, settings());
    groups->show();
}

void Tasks::openInitiators() {
    auto initiators = new TaskInitiators(m_database, settings());
    initiators->show();
}

void Tasks::updateButtonsState() {
    const bool isRowSelected = m_table->currentRow() >= 0;
    m_editButton->setEnabled(isRowSelected);
    m_deleteButton->setEnabled(isRowSelected);
}

TableWidget* Tasks::createTable() {
    QStringList labels = { "Id", tr("Date"), tr("Group"), tr("Initiator"), tr("Name"), tr("Completed") };
    m_table = new TableWidget(labels);
    m_table->horizontalHeader()->setSectionResizeMode(int(Column::Name), QHeaderView::ResizeMode::Stretch);
    m_table->setColumnHidden(int(Column::Id), true);

    connect(m_table, &QTableWidget::currentCellChanged, this, &Tasks::updateButtonsState);
    connect(m_table, &QTableWidget::doubleClicked, this, &Tasks::edit);

    return m_table;
}

QVBoxLayout* Tasks::createButtons() {
    auto addButton = new QPushButton(tr("Add..."));
    connect(addButton, &QPushButton::clicked, this, &Tasks::add);

    m_editButton = new QPushButton(tr("Edit..."));
    m_editButton->setEnabled(false);
    connect(m_editButton, &QPushButton::clicked, this, &Tasks::edit);

    m_deleteButton = new QPushButton(tr("Delete..."));
    m_deleteButton->setEnabled(false);
    connect(m_deleteButton, &QPushButton::clicked, this, &Tasks::deleteTask);

    auto groupsButton = new QPushButton(tr("Groups..."));
    connect(groupsButton, &QPushButton::clicked, this, &Tasks::openGroups);

    auto initiatorsButton = new QPushButton(tr("Initiators..."));
    connect(initiatorsButton, &QPushButton::clicked, this, &Tasks::openInitiators);

    auto buttonLayout = new QVBoxLayout;
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addWidget(groupsButton);
    buttonLayout->addWidget(initiatorsButton);
    buttonLayout->addStretch();

    return buttonLayout;
}

void Tasks::load() {
    m_table->setRowCount(0);
    const bool isBlocked = m_table->blockSignals(true);
    const auto initiators = m_database->tasks();

    for (const auto& initiator : initiators) {
        addRow(initiator);
    }

    m_table->blockSignals(isBlocked);
    m_table->selectRow(0);
}

void Tasks::addRow(const Task& task) {
    m_table->insertRow(m_table->rowCount());
    const int lastRowIndex = m_table->rowCount() - 1;

    auto idItem = new QTableWidgetItem(task.id.toString());
    m_table->setItem(lastRowIndex, int(Column::Id), idItem);

    auto dateItem = new QTableWidgetItem(task.date.toString(Task::DateFormat));
    m_table->setItem(lastRowIndex, int(Column::Date), dateItem);

    auto groupItem = new QTableWidgetItem(task.groupName);
    m_table->setItem(lastRowIndex, int(Column::Group), groupItem);

    auto initiatorItem = new QTableWidgetItem(task.initiator);
    m_table->setItem(lastRowIndex, int(Column::Initiator), initiatorItem);

    auto nameItem = new QTableWidgetItem(task.name);
    m_table->setItem(lastRowIndex, int(Column::Name), nameItem);

    auto competedItem = new QTableWidgetItem(task.completed ? tr("Yes") : tr("No"));
    m_table->setItem(lastRowIndex, int(Column::Completed), competedItem);
}
