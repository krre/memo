#include "TaskTable.h"
#include "TaskEditor.h"
#include "TaskGroupTable.h"
#include "TaskInitiatorTable.h"
#include "TaskDetailList.h"
#include "TaskTypes.h"
#include "ui/widget/TableWidget.h"
#include "database/Database.h"
#include "core/Application.h"
#include <QPushButton>
#include <QComboBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QVBoxLayout>

TaskTable::TaskTable(Database* database, Settings* settings) : StandardWindow(settings), m_database(database) {
    setWindowTitle(tr("Tasks"));

    m_table = createTable();

    auto horizontalLayout = new QHBoxLayout;
    horizontalLayout->addWidget(m_table);
    horizontalLayout->addLayout(createButtons());

    auto verticalLayout = new QVBoxLayout;
    verticalLayout->addLayout(createFilters());
    verticalLayout->addLayout(horizontalLayout);

    setLayout(verticalLayout);
    loadInitiators(0);
}

QString TaskTable::settingsGroup() const {
    return "Tasks";
}

void TaskTable::add() {
    TaskEditor taskEditor(m_groupComboBox->currentData().toInt(), m_initiatorComboBox->currentData().toInt(), m_database, this);

    if (taskEditor.exec() == QDialog::Accepted) {
        loadTasks(m_initiatorComboBox->currentIndex());
    }
}

void TaskTable::edit() {
    Id id = m_table->item(m_table->currentRow(), int(Column::Id))->text().toInt();
    TaskEditor taskEditor(id, m_database, this);

    if (taskEditor.exec() == QDialog::Accepted) {
        loadTasks(m_initiatorComboBox->currentIndex());
    }
}

void TaskTable::deleteTask() {
    if (QMessageBox::question(this, Application::Name, tr("Are you want to delete task?")) != QMessageBox::Yes) {
        return;
    }

    int row = m_table->currentRow();
    Id id = m_table->item(row, int(Column::Id))->text().toInt();

    m_database->deleteTask(id);
    m_table->removeRow(row);

    m_table->setCurrentCell(-1, 0);
}

void TaskTable::openGroupTable() {
    auto groupTable = new TaskGroupTable(m_database, settings());
    groupTable->show();
}

void TaskTable::openInitiatorTable() {
    auto initiatorTable = new TaskInitiatorTable(m_database, settings());
    initiatorTable->show();
}

void TaskTable::openDetail() {
    Id groupId = m_groupComboBox->currentData().toUInt();
    Id initiatorId = m_initiatorComboBox->currentData().toUInt();
    auto completedFilter = static_cast<CompletedFilter>(m_completedTaskComboBox->currentIndex());

    auto detailList = new TaskDetailList(groupId, initiatorId, completedFilter, m_database, settings());
    connect(detailList, &TaskDetailList::dataChanged, this, [this] { loadTasks(m_initiatorComboBox->currentIndex()); });
    detailList->show();
}

void TaskTable::updateButtonsState() {
    const bool isRowSelected = m_table->currentRow() >= 0;
    m_editButton->setEnabled(isRowSelected);
    m_deleteButton->setEnabled(isRowSelected);
    m_detailButton->setEnabled(isRowSelected);
}

void TaskTable::loadInitiators(int groupIndex) {
    m_initiatorComboBox->clear();
    m_initiatorComboBox->addItem(tr("All initiators"), 0);

    Id groupId = m_groupComboBox->itemData(groupIndex).toInt();

    for (const auto& initiator : m_database->taskInitiators()) {
        if (groupId == 0 || groupId == initiator.groupId) {
            m_initiatorComboBox->addItem(initiator.name, initiator.id.value());
        }
    }
}

void TaskTable::loadTasks(int initiatorIndex) {
    m_table->setRowCount(0);
    const bool isBlocked = m_table->blockSignals(true);

    Id groupId = m_groupComboBox->currentData().toInt();
    Id initiatorId = m_initiatorComboBox->itemData(initiatorIndex).toInt();
    CompletedFilter completedFilter = static_cast<CompletedFilter>(m_completedTaskComboBox->currentIndex());

    for (const auto& task : m_database->tasks()) {
        if (testTask(groupId, initiatorId, completedFilter, task)) {
            addRow(task);
        }
    }

    m_table->blockSignals(isBlocked);
    m_table->selectRow(0);
}

QHBoxLayout* TaskTable::createFilters() {
    m_groupComboBox = new QComboBox;
    m_groupComboBox->addItem(tr("All groups"), 0);
    connect(m_groupComboBox, &QComboBox::currentIndexChanged, this, &TaskTable::loadInitiators);

    for (const auto& group : m_database->taskGroups()) {
        m_groupComboBox->addItem(group.name, group.id.value());
    }

    m_initiatorComboBox = new QComboBox;
    m_initiatorComboBox->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    connect(m_initiatorComboBox, &QComboBox::currentIndexChanged, this, &TaskTable::loadTasks);

    m_completedTaskComboBox = new QComboBox;
    m_completedTaskComboBox->addItem(tr("All tasks"));
    m_completedTaskComboBox->addItem(tr("Uncompleted"));
    m_completedTaskComboBox->addItem(tr("Completed"));
    m_completedTaskComboBox->setCurrentIndex(static_cast<int>(CompletedFilter::Uncompleted));

    connect(m_completedTaskComboBox, &QComboBox::currentIndexChanged, this, [this] {
        loadTasks(m_initiatorComboBox->currentIndex());
    });

    auto filterLayout = new QHBoxLayout;
    filterLayout->addWidget(m_groupComboBox);
    filterLayout->addWidget(m_initiatorComboBox);
    filterLayout->addWidget(m_completedTaskComboBox);
    filterLayout->addStretch();

    return filterLayout;
}

TableWidget* TaskTable::createTable() {
    QStringList labels = { "Id", tr("Date"), tr("Group"), tr("Initiator"), tr("Name"), tr("Completed") };
    auto table = new TableWidget(labels);
    table->horizontalHeader()->setSectionResizeMode(int(Column::Name), QHeaderView::ResizeMode::Stretch);
    table->setColumnHidden(int(Column::Id), true);

    connect(table, &QTableWidget::currentCellChanged, this, &TaskTable::updateButtonsState);
    connect(table, &QTableWidget::doubleClicked, this, &TaskTable::edit);

    return table;
}

QVBoxLayout* TaskTable::createButtons() {
    auto addButton = new QPushButton(tr("Add..."));
    connect(addButton, &QPushButton::clicked, this, &TaskTable::add);

    m_editButton = new QPushButton(tr("Edit..."));
    m_editButton->setEnabled(false);
    connect(m_editButton, &QPushButton::clicked, this, &TaskTable::edit);

    m_deleteButton = new QPushButton(tr("Delete..."));
    m_deleteButton->setEnabled(false);
    connect(m_deleteButton, &QPushButton::clicked, this, &TaskTable::deleteTask);

    auto groupsButton = new QPushButton(tr("Groups..."));
    connect(groupsButton, &QPushButton::clicked, this, &TaskTable::openGroupTable);

    auto initiatorsButton = new QPushButton(tr("Initiators..."));
    connect(initiatorsButton, &QPushButton::clicked, this, &TaskTable::openInitiatorTable);

    m_detailButton = new QPushButton(tr("Detail..."));
    connect(m_detailButton, &QPushButton::clicked, this, &TaskTable::openDetail);

    auto buttonLayout = new QVBoxLayout;
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addWidget(groupsButton);
    buttonLayout->addWidget(initiatorsButton);
    buttonLayout->addWidget(m_detailButton);
    buttonLayout->addStretch();

    return buttonLayout;
}

void TaskTable::addRow(const Task& task) {
    m_table->insertRow(m_table->rowCount());
    const int lastRowIndex = m_table->rowCount() - 1;

    m_table->setItem(lastRowIndex, int(Column::Id), new IdTableWidgetItem(task.id));
    m_table->setItem(lastRowIndex, int(Column::Date), new DateTableWidgetItem(task.date));
    m_table->setItem(lastRowIndex, int(Column::Group), new QTableWidgetItem(task.group));
    m_table->setItem(lastRowIndex, int(Column::Initiator), new QTableWidgetItem(task.initiator));
    m_table->setItem(lastRowIndex, int(Column::Name), new QTableWidgetItem(task.name));
    m_table->setItem(lastRowIndex, int(Column::Completed), new BoolTableWidgetItem(task.completed));
}
