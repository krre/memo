#include "Reminders.h"
#include "ReminderEditor.h"
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QVBoxLayout>

Reminders::Reminders(Database* database, Settings* settings) : StandardWindow(settings), m_database(database) {
    setWindowTitle(tr("Reminders"));

    auto horizontalLayout = new QHBoxLayout;
    horizontalLayout->addWidget(createTable());
    horizontalLayout->addLayout(createButtons());

    setLayout(horizontalLayout);
}

QString Reminders::settingsGroup() const {
    return "Reminders";
}

void Reminders::add() {
    ReminderEditor reminderEditor({}, m_database, this);

    if (reminderEditor.exec() == QDialog::Rejected) return;
}

void Reminders::edit() {

}

void Reminders::deleteRemind() {

}

QTableWidget* Reminders::createTable() {
    QStringList labels = { "Id", tr("Name"), tr("Mode"), tr("Enabled") };
    m_table = new QTableWidget(0, labels.count());
    m_table->setHorizontalHeaderLabels(labels);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->horizontalHeader()->setSectionResizeMode(int(Column::Name), QHeaderView::ResizeMode::Stretch);
    m_table->setColumnHidden(int(Column::Id), true);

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
