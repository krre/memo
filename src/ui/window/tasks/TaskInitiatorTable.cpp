#include "TaskInitiatorTable.h"
#include "TaskInitiatorEditor.h"
#include "ui/widget/TableWidget.h"
#include "database/Database.h"
#include "core/Application.h"
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>
#include <QVBoxLayout>

TaskInitiatorTable::TaskInitiatorTable(Database* database, Settings* settings) : StandardWindow(settings), m_database(database) {
    setWindowTitle(tr("Task Initiators"));

    auto horizontalLayout = new QHBoxLayout;
    horizontalLayout->addWidget(createTable());
    horizontalLayout->addLayout(createButtons());

    setLayout(horizontalLayout);
    load();
}

QString TaskInitiatorTable::settingsGroup() const {
    return "TaskInitiators";
}

void TaskInitiatorTable::add() {
    TaskInitiatorEditor taskInitiatorEditor({}, m_database, this);

    if (taskInitiatorEditor.exec() == QDialog::Accepted) {
        load();
    }
}

void TaskInitiatorTable::edit() {
    Id id = m_table->item(m_table->currentRow(), int(Column::Id))->text().toInt();
    TaskInitiatorEditor taskInitiatorEditor(id, m_database, this);

    if (taskInitiatorEditor.exec() == QDialog::Accepted) {
        load();
    }
}

void TaskInitiatorTable::deleteInitiator() {
    if (QMessageBox::question(this, Application::Name, tr("Are you want to delete initiator?")) != QMessageBox::Yes) {
        return;
    }

    int row = m_table->currentRow();
    Id id = m_table->item(row, int(Column::Id))->text().toInt();

    m_database->deleteTaskInitiator(id);
    m_table->removeRow(row);

    m_table->setCurrentCell(-1, 0);
}

void TaskInitiatorTable::updateButtonsState() {
    const bool isRowSelected = m_table->currentRow() >= 0;
    m_editButton->setEnabled(isRowSelected);
    m_deleteButton->setEnabled(isRowSelected);
}

TableWidget* TaskInitiatorTable::createTable() {
    QStringList labels = { "Id", tr("Group"), tr("Name") };
    m_table = new TableWidget(labels);
    m_table->horizontalHeader()->setSectionResizeMode(int(Column::Name), QHeaderView::ResizeMode::Stretch);
    m_table->setColumnHidden(int(Column::Id), true);

    connect(m_table, &QTableWidget::currentCellChanged, this, &TaskInitiatorTable::updateButtonsState);
    connect(m_table, &QTableWidget::doubleClicked, this, &TaskInitiatorTable::edit);

    return m_table;
}

QVBoxLayout* TaskInitiatorTable::createButtons() {
    auto addButton = new QPushButton(tr("Add..."));
    connect(addButton, &QPushButton::clicked, this, &TaskInitiatorTable::add);

    m_editButton = new QPushButton(tr("Edit..."));
    m_editButton->setEnabled(false);
    connect(m_editButton, &QPushButton::clicked, this, &TaskInitiatorTable::edit);

    m_deleteButton = new QPushButton(tr("Delete..."));
    m_deleteButton->setEnabled(false);
    connect(m_deleteButton, &QPushButton::clicked, this, &TaskInitiatorTable::deleteInitiator);

    auto buttonLayout = new QVBoxLayout;
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addStretch();

    return buttonLayout;
}

void TaskInitiatorTable::load() {
    m_table->setRowCount(0);
    const bool isBlocked = m_table->blockSignals(true);
    const auto initiators = m_database->taskInitiators();

    for (const auto& initiator : initiators) {
        addRow(initiator);
    }

    m_table->blockSignals(isBlocked);
    m_table->selectRow(0);
}

void TaskInitiatorTable::addRow(const TaskInitiator& initiator) {
    m_table->insertRow(m_table->rowCount());
    const int lastRowIndex = m_table->rowCount() - 1;

    m_table->setItem(lastRowIndex, int(Column::Id), new IdTableWidgetItem(initiator.id));
    m_table->setItem(lastRowIndex, int(Column::Group), new QTableWidgetItem(initiator.group));
    m_table->setItem(lastRowIndex, int(Column::Name), new QTableWidgetItem(initiator.name));
}
