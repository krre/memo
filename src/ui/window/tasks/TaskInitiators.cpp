#include "TaskInitiators.h"
#include "TaskInitiatorEditor.h"
#include "ui/widget/TableWidget.h"
#include "database/Database.h"
#include "core/Application.h"
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>
#include <QVBoxLayout>

TaskInitiators::TaskInitiators(Database* database, Settings* settings) : StandardWindow(settings), m_database(database) {
    setWindowTitle(tr("Task Initiators"));

    auto horizontalLayout = new QHBoxLayout;
    horizontalLayout->addWidget(createTable());
    horizontalLayout->addLayout(createButtons());

    setLayout(horizontalLayout);
    load();
}

QString TaskInitiators::settingsGroup() const {
    return "TaskInitiators";
}

void TaskInitiators::add() {
    TaskInitiatorEditor taskInitiatorEditor({}, m_database, this);

    if (taskInitiatorEditor.exec() == QDialog::Accepted) {
        load();
    }
}

void TaskInitiators::edit() {
    Id id = m_table->item(m_table->currentRow(), int(Column::Id))->text().toInt();
    TaskInitiatorEditor taskInitiatorEditor(id, m_database, this);

    if (taskInitiatorEditor.exec() == QDialog::Accepted) {
        load();
    }
}

void TaskInitiators::deleteInitiator() {
    if (QMessageBox::question(this, Application::Name, tr("Are you want to delete initiator?")) != QMessageBox::Yes) {
        return;
    }

    int row = m_table->currentRow();
    Id id = m_table->item(row, int(Column::Id))->text().toInt();

    // m_database->removeInitiator(id);
    m_table->removeRow(row);

    m_table->setCurrentCell(-1, 0);
}

TableWidget* TaskInitiators::createTable() {
    QStringList labels = { "Id", tr("Group"), tr("Name") };
    m_table = new TableWidget(labels);
    m_table->horizontalHeader()->setSectionResizeMode(int(Column::Name), QHeaderView::ResizeMode::Stretch);
    m_table->setColumnHidden(int(Column::Id), true);

    return m_table;
}

QVBoxLayout* TaskInitiators::createButtons() {
    auto addButton = new QPushButton(tr("Add..."));
    connect(addButton, &QPushButton::clicked, this, &TaskInitiators::add);

    m_editButton = new QPushButton(tr("Edit..."));
    m_editButton->setEnabled(false);
    connect(m_editButton, &QPushButton::clicked, this, &TaskInitiators::edit);

    m_deleteButton = new QPushButton(tr("Delete..."));
    m_deleteButton->setEnabled(false);
    connect(m_deleteButton, &QPushButton::clicked, this, &TaskInitiators::deleteInitiator);

    auto buttonLayout = new QVBoxLayout;
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addStretch();

    return buttonLayout;
}

void TaskInitiators::load() {

}
