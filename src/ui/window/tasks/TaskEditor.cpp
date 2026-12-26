#include "TaskEditor.h"
#include "database/Database.h"
#include <QDateEdit>
#include <QComboBox>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QCheckBox>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QFormLayout>

TaskEditor::TaskEditor(Id groupId, Id initiatorId, Database* database, QWidget* parent) : TaskEditor(database, parent) {
    m_groupComboBox->setCurrentIndex(m_groupComboBox->findData(groupId.value()));
    m_initiatorComboBox->setCurrentIndex(m_initiatorComboBox->findData(initiatorId.value()));
}

TaskEditor::TaskEditor(Id id, Database* database, QWidget* parent) : TaskEditor(database, parent) {
    m_id = id;
    load(id);
}

TaskEditor::TaskEditor(Database* database, QWidget* parent) : StandardDialog(parent), m_database(database) {
    setWindowTitle(tr("Task"));

    m_dateEdit = new QDateEdit(QDate::currentDate());
    m_groupComboBox = new QComboBox;

    const auto groups = database->taskGroups();

    for (const auto& group: groups) {
        m_groupComboBox->addItem(group.name, group.id.value());
    }

    m_initiatorComboBox = new QComboBox;
    m_nameEdit = new QLineEdit;
    m_descriptionEdit = new QPlainTextEdit;
    m_completedCheckBox = new QCheckBox(tr("Completed"));

    auto layout = new QFormLayout;
    layout->addRow(tr("Date:"), m_dateEdit);
    layout->addRow(tr("Group:"), m_groupComboBox);
    layout->addRow(tr("Initiator:"), m_initiatorComboBox);
    layout->addRow(tr("Name:"), m_nameEdit);
    layout->addRow(tr("Description:"), m_descriptionEdit);
    layout->addWidget(m_completedCheckBox);

    layout->itemAt(layout->indexOf(m_dateEdit))->setAlignment(Qt::AlignLeft);
    layout->itemAt(layout->indexOf(m_groupComboBox))->setAlignment(Qt::AlignLeft);
    layout->itemAt(layout->indexOf(m_initiatorComboBox))->setAlignment(Qt::AlignLeft);

    setContentLayout(layout, false);
    resizeToWidth(800);

    connect(m_groupComboBox, &QComboBox::currentIndexChanged, this, &TaskEditor::loadInitiators);
    loadInitiators(0);
}

void TaskEditor::accept() {
    Task task;
    task.id = m_id;
    task.date = m_dateEdit->date();
    task.initiatorId = m_initiatorComboBox->currentData().toInt();
    task.name = m_nameEdit->text();
    task.description = m_descriptionEdit->toPlainText();
    task.completed = m_completedCheckBox->isChecked();

    if (m_id.isValid()) {
        m_database->updateTask(task);
    } else {
        m_database->insertTask(task);
    }

    StandardDialog::accept();
}

void TaskEditor::loadInitiators(int groupIndex) {
    m_initiatorComboBox->clear();
    const auto inititators = m_database->taskInitiators();
    Id groupId = m_groupComboBox->currentData().toInt();

    for (const auto& initiator: inititators) {
        if (initiator.groupId == groupId) {
            m_initiatorComboBox->addItem(initiator.name, initiator.id.value());
        }
    }

    buttonBox()->button(QDialogButtonBox::Ok)->setEnabled(m_initiatorComboBox->count());
}

void TaskEditor::load(Id id) {
    if (!id.isValid()) return;

    Task task = m_database->task(id);
    m_id = task.id;
    m_dateEdit->setDate(task.date);
    m_groupComboBox->setCurrentIndex(m_groupComboBox->findData(task.groupId.value()));
    m_initiatorComboBox->setCurrentIndex(m_initiatorComboBox->findData(task.initiatorId.value()));
    m_nameEdit->setText(task.name);
    m_descriptionEdit->setPlainText(task.description);
    m_completedCheckBox->setChecked(task.completed);
}
