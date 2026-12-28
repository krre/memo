#include "TaskGroupTable.h"
#include "database/Database.h"
#include "ui/widget/TableWidget.h"
#include "core/Application.h"
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>
#include <QHBoxLayout>

TaskGroupTable::TaskGroupTable(Database* database, Settings* settings) : StandardWindow(settings), m_database(database) {
    setWindowTitle(tr("Task Groups"));

    auto horizontalLayout = new QHBoxLayout;
    horizontalLayout->addWidget(createTable());
    horizontalLayout->addLayout(createButtons());

    setLayout(horizontalLayout);
    load();
}

QString TaskGroupTable::settingsGroup() const {
    return "TaskGroups";
}

void TaskGroupTable::add() {
    QString name = tr("New group");
    Id id = m_database->insertTaskGroup(name);

    const bool isBlocked = m_table->blockSignals(true);
    addRow(TaskGroup(id.value(), name));
    m_table->blockSignals(isBlocked);
}

void TaskGroupTable::edit() {
    m_table->editItem(m_table->item(m_table->currentIndex().row(), m_table->currentIndex().column()));
}

void TaskGroupTable::deleteGroup() {
    if (QMessageBox::question(this, Application::Name, tr("Are you want to delete task group?")) != QMessageBox::Yes) {
        return;
    }

    int row = m_table->currentRow();
    Id id = m_table->item(row, int(Column::Id))->text().toInt();

    m_database->deleteTaskGroup(id);
    m_table->removeRow(row);

    m_table->setCurrentCell(-1, 0);
}

void TaskGroupTable::load() {
    m_table->setRowCount(0);
    const bool isBlocked = m_table->blockSignals(true);
    const auto groups = m_database->taskGroups();

    for (const auto& group : groups) {
        addRow(group);
    }

    m_table->blockSignals(isBlocked);
    m_table->selectRow(0);
}

void TaskGroupTable::updateButtonsState() {
    const bool isRowSelected = m_table->currentRow() >= 0;
    m_editButton->setEnabled(isRowSelected);
    m_deleteButton->setEnabled(isRowSelected);
}

void TaskGroupTable::onCellChanged(int row, int column) {
    Q_UNUSED(column)

    TaskGroup group;
    group.id = m_table->item(row, int(Column::Id))->text().toInt();
    group.name = m_table->item(row, int(Column::Name))->text();

    m_database->updateTaskGroup(group);
}

TableWidget* TaskGroupTable::createTable() {
    QStringList labels = { tr("Id"), tr("Name") };

    m_table = new TableWidget(labels);
    m_table->setSelectionBehavior(QAbstractItemView::SelectItems);
    m_table->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    m_table->horizontalHeader()->setSectionResizeMode(int(Column::Name), QHeaderView::ResizeMode::Stretch);
    m_table->setColumnHidden(int(Column::Id), true);

    connect(m_table, &QTableWidget::currentCellChanged, this, &TaskGroupTable::updateButtonsState);
    connect(m_table, &QTableWidget::cellChanged, this, &TaskGroupTable::onCellChanged);

    return m_table;
}

QVBoxLayout* TaskGroupTable::createButtons() {
    auto addButton = new QPushButton(tr("Add"));
    connect(addButton, &QPushButton::clicked, this, &TaskGroupTable::add);

    m_editButton = new QPushButton(tr("Edit"));
    m_editButton->setEnabled(false);
    connect(m_editButton, &QPushButton::clicked, this, &TaskGroupTable::edit);

    m_deleteButton = new QPushButton(tr("Delete..."));
    m_deleteButton->setEnabled(false);
    connect(m_deleteButton, &QPushButton::clicked, this, &TaskGroupTable::deleteGroup);

    auto buttonLayout = new QVBoxLayout;
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addStretch();

    return buttonLayout;
}

void TaskGroupTable::addRow(const TaskGroup& group) {
    m_table->insertRow(m_table->rowCount());
    const int lastRowIndex = m_table->rowCount() - 1;

    m_table->setItem(lastRowIndex, int(Column::Id), new IdTableWidgetItem(group.id));
    m_table->setItem(lastRowIndex, int(Column::Name), new QTableWidgetItem(group.name));
}
