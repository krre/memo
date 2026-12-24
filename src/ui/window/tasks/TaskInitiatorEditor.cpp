#include "TaskInitiatorEditor.h"
#include "database/Database.h"
#include "core/Model.h"
#include <QComboBox>
#include <QLineEdit>
#include <QFormLayout>

TaskInitiatorEditor::TaskInitiatorEditor(Id id, Database* database, QWidget* parent)
    : StandardDialog(parent), m_id(id), m_database(database) {
    setWindowTitle(tr("Task Initiator"));

    m_groupComboBox = new QComboBox;
    const auto groups = database->taskGroups();

    for (const auto& group : groups) {
        m_groupComboBox->addItem(group.name, group.id.value());
    }

    m_nameEdit = new QLineEdit;

    auto layout = new QFormLayout;
    layout->addRow(tr("Group:"), m_groupComboBox);
    layout->addRow(tr("Name:"), m_nameEdit);

    layout->itemAt(layout->indexOf(m_groupComboBox))->setAlignment(Qt::AlignLeft);

    setContentLayout(layout, false);
    resizeToWidth(400);

    if (id.isValid()) {
        load(id);
    }
}

void TaskInitiatorEditor::accept() {
    TaskInitiator initiator;
    initiator.id = m_id;
    initiator.groupId = m_groupComboBox->currentData().toLongLong();
    initiator.name = m_nameEdit->text();

    if (m_id.isValid()) {
        m_database->updateTaskInitiator(initiator);
    } else {
        m_database->insertTaskInitiator(initiator);
    }

    StandardDialog::accept();
}

void TaskInitiatorEditor::load(Id id) {
    TaskInitiator initiator = m_database->taskInitiator(id);
    m_id = initiator.id;
    m_nameEdit->setText(initiator.name);
}
