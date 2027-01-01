#include "ReminderEditor.h"
#include "database/Database.h"
#include "core/Model.h"
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QCheckBox>
#include <QComboBox>
#include <QCalendarWidget>
#include <QDateEdit>
#include <QFormLayout>

ReminderEditor::ReminderEditor(Id id, Database* database, QWidget* parent)
    : StandardDialog(parent), m_id(id), m_database(database) {
    setWindowTitle(tr("Reminder"));

    m_nameEdit = new QLineEdit;

    m_descriptionEdit = new QPlainTextEdit;

    m_enabledCheckBox = new QCheckBox(tr("Enabled"));
    m_enabledCheckBox->setChecked(true);

    m_modeComboBox = new QComboBox;
    m_modeComboBox->addItem(Reminder::modeToString(Reminder::Mode::Once), int(Reminder::Mode::Once));
    m_modeComboBox->addItem(Reminder::modeToString(Reminder::Mode::Repeat), int(Reminder::Mode::Repeat));

    m_termDateEdit = new QDateEdit;
    m_termDateEdit->setDate(QDate::currentDate());
    m_termDateEdit->setCalendarPopup(true);
    m_termDateEdit->setCalendarWidget(new QCalendarWidget);

    m_daysOfMonthLineEdit = new QLineEdit;
    m_daysOfMonthLineEdit->setPlaceholderText(tr("days of month"));
    m_daysOfMonthLineEdit->setValidator(new QIntValidator());

    m_weekLayout = new QHBoxLayout;

    QLocale loc;

    for (int i = 0; i < 7; ++i) {
        auto checkBox = new QCheckBox(loc.dayName(i + 1, QLocale::ShortFormat));
        m_weekLayout->addWidget(checkBox);
    }

    auto periodLayout = new QHBoxLayout;
    periodLayout->addWidget(m_daysOfMonthLineEdit);
    periodLayout->addLayout(m_weekLayout);
    periodLayout->addStretch(1);

    auto layout = new QFormLayout;
    layout->addRow(tr("Name:"), m_nameEdit);
    layout->addRow(tr("Description:"), m_descriptionEdit);
    layout->addRow(tr("Mode:"), m_modeComboBox);
    layout->addRow(tr("Term:"), m_termDateEdit);
    layout->addRow(tr("Period:"), periodLayout);
    layout->addRow(m_enabledCheckBox);

    layout->itemAt(layout->indexOf(m_modeComboBox))->setAlignment(Qt::AlignLeft);
    layout->itemAt(layout->indexOf(m_termDateEdit))->setAlignment(Qt::AlignLeft);

    auto setMode = [=, this] (int index) {
        Reminder::Mode mode = static_cast<Reminder::Mode>(index);
        layout->setRowVisible(m_termDateEdit, mode == Reminder::Mode::Once);
        layout->setRowVisible(periodLayout, mode == Reminder::Mode::Repeat);
    };

    connect(m_modeComboBox, &QComboBox::currentIndexChanged, this, setMode);
    setMode(0);

    setContentLayout(layout, false);
    resizeToWidth(600);

    if (id.isValid()) {
        load(id);
    }
}

void ReminderEditor::accept() {
    Reminder reminder;
    reminder.id = m_id;
    reminder.name = m_nameEdit->text();
    reminder.description = m_descriptionEdit->toPlainText();
    reminder.mode = static_cast<Reminder::Mode>(m_modeComboBox->currentIndex());
    reminder.term = m_termDateEdit->date();
    reminder.daysOfMonth = monthToDays();
    reminder.daysOfWeek = weekToDays();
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
    m_nameEdit->setText(reminder.name);
    m_descriptionEdit->setPlainText(reminder.description);
    m_modeComboBox->setCurrentIndex(static_cast<int>(reminder.mode));
    m_termDateEdit->setDate(reminder.term);
    daysToMonth(reminder.daysOfMonth);
    daysToWeek(reminder.daysOfWeek);
    m_enabledCheckBox->setChecked(reminder.enabled);
}

Reminder::Days ReminderEditor::monthToDays() const {
    Reminder::Days result;
    const auto days = m_daysOfMonthLineEdit->text().split(",");

    for (const QString& day : days) {
        if (auto num = day.toInt()) {
            result.append(num);
        }
    }

    return result;
}

void ReminderEditor::daysToMonth(const Reminder::Days& days) const {
    QString result;

    if (days.count()) {
        for (const int day : days) {
            result += QString::number(day) + ",";
        }

        result.chop(1);
    }

    m_daysOfMonthLineEdit->setText(result);
}

Reminder::Days ReminderEditor::weekToDays() const {
    Reminder::Days result;

    for (int i = 0; i < m_weekLayout->count(); i++) {
        if (static_cast<QCheckBox*>(m_weekLayout->itemAt(i)->widget())->isChecked()) {
            result.append(i);
        }
    }

    return result;
}

void ReminderEditor::daysToWeek(const Reminder::Days& days) {
    for (int day : days) {
        static_cast<QCheckBox*>(m_weekLayout->itemAt(day)->widget())->setChecked(true);
    }
}
