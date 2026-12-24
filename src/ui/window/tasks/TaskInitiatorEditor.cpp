#include "TaskInitiatorEditor.h"
#include <QComboBox>
#include <QLineEdit>
#include <QFormLayout>

TaskInitiatorEditor::TaskInitiatorEditor(Id id, Database* database, QWidget* parent)
    : StandardDialog(parent), m_id(id), m_database(database) {
    setWindowTitle(tr("Task Initiator"));

    m_groupComboBox = new QComboBox;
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

void TaskInitiatorEditor::load(Id id) {

}
