#include "Tasks.h"
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QVBoxLayout>

Tasks::Tasks(Database* database, Settings* settings) : StandardWindow(settings), m_database(database) {
    setWindowTitle(tr("Tasks"));

    auto horizontalLayout = new QHBoxLayout;
    horizontalLayout->addWidget(createTable());
    horizontalLayout->addLayout(createButtons());

    setLayout(horizontalLayout);
}

QString Tasks::settingsGroup() const {
    return "Tasks";
}

void Tasks::add() {

}

void Tasks::edit() {

}

void Tasks::deleteTask() {

}

void Tasks::openTags() {

}

QTableWidget* Tasks::createTable() {
    QStringList labels = { "Id", tr("Date"), tr("Initiator"), tr("Name") };
    m_table = new QTableWidget(0, labels.count());
    m_table->setHorizontalHeaderLabels(labels);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->horizontalHeader()->setSectionResizeMode(int(Column::Name), QHeaderView::ResizeMode::Stretch);
    m_table->setColumnHidden(int(Column::Id), true);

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

    auto buttonLayout = new QVBoxLayout;
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addStretch();

    return buttonLayout;
}
