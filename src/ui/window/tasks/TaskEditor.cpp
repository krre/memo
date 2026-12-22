#include "TaskEditor.h"
#include <QDateEdit>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QCheckBox>
#include <QFormLayout>

TaskEditor::TaskEditor(Id id, Database* database, QWidget* parent)
    : StandardDialog(parent), m_id(id), m_database(database) {
    setWindowTitle(tr("Task"));

    m_dateEdit = new QDateEdit(QDate::currentDate());
    m_initiatorEdit = new QLineEdit;
    m_nameEdit = new QLineEdit;
    m_descriptionEdit = new QPlainTextEdit;
    m_completedCheckBox = new QCheckBox(tr("Completed"));

    auto layout = new QFormLayout;
    layout->addRow(tr("Date:"), m_dateEdit);
    layout->addRow(tr("Initiator:"), m_initiatorEdit);
    layout->addRow(tr("Name:"), m_nameEdit);
    layout->addRow(tr("Description:"), m_descriptionEdit);
    layout->addWidget(m_completedCheckBox);

    layout->itemAt(layout->indexOf(m_dateEdit))->setAlignment(Qt::AlignLeft);

    setContentLayout(layout, false);
    resizeToWidth(800);

    if (id.isValid()) {
        load(id);
    }
}

void TaskEditor::load(Id id) {

}
