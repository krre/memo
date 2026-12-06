#include "ReminderEditor.h"
#include "database/Database.h"
#include "core/Model.h"
#include <QLineEdit>
#include <QCheckBox>
#include <QComboBox>
#include <QDateTimeEdit>
#include <QFormLayout>

ReminderEditor::ReminderEditor(Id id, Database* database, QWidget* parent)
    : StandardDialog(parent), m_id(id), m_database(database) {
    setWindowTitle(tr("Reminder"));

    m_nameLineEdit = new QLineEdit;
    m_enabledCheckBox = new QCheckBox(tr("Enabled"));
    m_enabledCheckBox->setChecked(true);

    m_modeComboBox = new QComboBox;
    m_modeComboBox->addItem(Reminder::modeToString(Reminder::Mode::Once), int(Reminder::Mode::Once));
    m_modeComboBox->addItem(Reminder::modeToString(Reminder::Mode::Repeat), int(Reminder::Mode::Repeat));

    m_termDateTimeEdit = new QDateTimeEdit;
    m_termDateTimeEdit->setDate(QDateTime::currentDateTime().date());

    m_daysOfMonthLineEdit = new QLineEdit;
    m_daysOfMonthLineEdit->setPlaceholderText(tr("days of month"));
    m_daysOfMonthLineEdit->setValidator(new QIntValidator());

    m_daysOfWeekLineEdit = new QLineEdit;
    m_daysOfWeekLineEdit->setPlaceholderText(tr("days of week"));

    auto periodLayout = new QHBoxLayout;
    periodLayout->addWidget(m_daysOfMonthLineEdit);
    periodLayout->addWidget(m_daysOfWeekLineEdit);
    periodLayout->addStretch(1);

    auto layout = new QFormLayout;
    layout->addRow(tr("Name:"), m_nameLineEdit);
    layout->addRow(tr("Mode:"), m_modeComboBox);
    layout->addRow(tr("Term:"), m_termDateTimeEdit);
    layout->addRow(tr("Period:"), periodLayout);
    layout->addRow(m_enabledCheckBox);

    layout->itemAt(layout->indexOf(m_modeComboBox))->setAlignment(Qt::AlignLeft);
    layout->itemAt(layout->indexOf(m_termDateTimeEdit))->setAlignment(Qt::AlignLeft);

    auto setMode = [=, this] (int index) {
        Reminder::Mode mode = static_cast<Reminder::Mode>(index);
        layout->setRowVisible(m_termDateTimeEdit, mode == Reminder::Mode::Once);
        layout->setRowVisible(periodLayout, mode == Reminder::Mode::Repeat);
    };

    connect(m_modeComboBox, &QComboBox::currentIndexChanged, this, setMode);
    setMode(0);

    setContentLayout(layout);
    resizeToWidth(600);

    if (id.isValid()) {
        load(id);
    }
}

void ReminderEditor::accept() {
    Reminder reminder;
    reminder.id = m_id;
    reminder.name = m_nameLineEdit->text();
    reminder.mode = static_cast<Reminder::Mode>(m_modeComboBox->currentIndex());
    reminder.term = m_termDateTimeEdit->dateTime();
    reminder.daysOfMonth = daysToList(m_daysOfMonthLineEdit->text(), 2);
    reminder.daysOfWeek = daysToList(m_daysOfWeekLineEdit->text(), 1);
    reminder.enabled = m_enabledCheckBox->isChecked();

    if (m_id.isValid()) {
        m_database->updateReminder(reminder);
    } else {
        m_database->insertReminder(reminder);
    }

    StandardDialog::accept();
}

void ReminderEditor::load(Id id) {
    Reminder reminder = m_database->reminder(id);
    m_id = reminder.id;
    m_nameLineEdit->setText(reminder.name);
    m_modeComboBox->setCurrentIndex(static_cast<int>(reminder.mode));
    m_termDateTimeEdit->setDateTime(reminder.term);
    m_daysOfMonthLineEdit->setText(listToDays(reminder.daysOfMonth, 2));
    m_daysOfWeekLineEdit->setText(listToDays(reminder.daysOfWeek, 1));
    m_enabledCheckBox->setChecked(reminder.enabled);
}

QVector<int> ReminderEditor::daysToList(const QString& days, int digits) const {
    QVector<int> result;

    for (int i = 0; i < days.length() / digits; i++) {
        result.append(days.mid(i * digits, digits).toInt());
    }

    return result;
}

QString ReminderEditor::listToDays(const QVector<int>& list, int digits) const {
    QString result;

    for (const int day : list) {
        result += QString::number(day).rightJustified(digits, '0');
    }

    return result;
}
