#include "ReminderEditor.h"
#include "ReminderTypes.h"
#include <QLineEdit>
#include <QCheckBox>
#include <QComboBox>
#include <QDateTimeEdit>
#include <QFormLayout>

ReminderEditor::ReminderEditor(Id id, QWidget* parent) : StandardDialog(parent), m_id(id) {
    setWindowTitle(tr("Reminder"));

    auto nameLineEdit = new QLineEdit;
    auto enabledCheckBox = new QCheckBox(tr("Enabled"));
    enabledCheckBox->setChecked(true);

    auto modeComboBox = new QComboBox;
    modeComboBox->addItem(modeToString(Mode::Once), int(Mode::Once));
    modeComboBox->addItem(modeToString(Mode::Repeat), int(Mode::Repeat));

    auto termDateTimeEdit = new QDateTimeEdit;
    termDateTimeEdit->setDate(QDateTime::currentDateTime().date());

    auto dayLineEdit = new QLineEdit;
    dayLineEdit->setPlaceholderText(tr("day"));
    dayLineEdit->setValidator(new QIntValidator());

    auto dayOfWeekLineEdit = new QLineEdit;
    dayOfWeekLineEdit->setPlaceholderText(tr("day of week"));

    auto periodLayout = new QHBoxLayout;
    periodLayout->addWidget(dayLineEdit);
    periodLayout->addWidget(dayOfWeekLineEdit);
    periodLayout->addStretch(1);

    auto layout = new QFormLayout;
    layout->addRow(tr("Name:"), nameLineEdit);
    layout->addRow(tr("Mode:"), modeComboBox);
    layout->addRow(tr("Term:"), termDateTimeEdit);
    layout->addRow(tr("Period:"), periodLayout);
    layout->addRow(enabledCheckBox);

    layout->itemAt(layout->indexOf(modeComboBox))->setAlignment(Qt::AlignLeft);
    layout->itemAt(layout->indexOf(termDateTimeEdit))->setAlignment(Qt::AlignLeft);

    auto setMode = [=] (int index) {
        Mode mode = static_cast<Mode>(index);
        layout->setRowVisible(termDateTimeEdit, mode == Mode::Once);
        layout->setRowVisible(periodLayout, mode == Mode::Repeat);
    };

    connect(modeComboBox, &QComboBox::currentIndexChanged, this, setMode);
    setMode(0);

    setContentLayout(layout);
    resizeToWidth(600);
}

void ReminderEditor::accept() {
    StandardDialog::accept();
}
