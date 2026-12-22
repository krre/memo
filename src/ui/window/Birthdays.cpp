#include "Birthdays.h"
#include "database/Database.h"
#include "ui/widget/TableWidget.h"
#include "core/Application.h"
#include <QCheckBox>
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QDateEdit>

DateDelegate::DateDelegate(QObject* parent) : QStyledItemDelegate(parent) {

}

QWidget* DateDelegate::createEditor(QWidget* parent, const QStyleOptionViewItem& option, const QModelIndex& index) const {
    auto editor = new QDateEdit(parent);
    editor->setCalendarPopup(true);
    editor->setDisplayFormat(Birthday::DateFormat);
    return editor;
}

void DateDelegate::setEditorData(QWidget* editor, const QModelIndex& index) const {
    QDate value = QDate::fromString(index.model()->data(index, Qt::EditRole).toString(), Birthday::DateFormat);

    if (!value.isValid()) {
        value = QDate::currentDate();
    }

    static_cast<QDateEdit*>(editor)->setDate(value);
}

void DateDelegate::setModelData(QWidget* editor, QAbstractItemModel* model, const QModelIndex& index) const {
    auto dateEdit = static_cast<QDateEdit*>(editor);
    model->setData(index, dateEdit->date().toString(Birthday::DateFormat), Qt::EditRole);
}

void DateDelegate::updateEditorGeometry(QWidget* editor, const QStyleOptionViewItem& option, const QModelIndex& index) const {
    editor->setGeometry(option.rect);
}

Birthdays::Birthdays(Database* database, Settings* settings) : StandardWindow(settings), m_database(database) {
    setWindowTitle(tr("Birthdays"));

    auto horizontalLayout = new QHBoxLayout;
    horizontalLayout->addWidget(createTable());
    horizontalLayout->addLayout(createButtons());

    setLayout(horizontalLayout);
    load();
}

void Birthdays::showToday() {
    m_todayCheckBox->setChecked(true);
    load();
}

QString Birthdays::settingsGroup() const {
    return "Birthdays";
}

void Birthdays::add() {
    Birthday birthday;
    birthday.date = QDate::currentDate();

    Id id = m_database->insertBirthday(birthday);

    const bool isBlocked = m_table->blockSignals(true);
    addRow(Birthday(id.value(), birthday.date, ""));
    m_table->blockSignals(isBlocked);
}

void Birthdays::edit() {
    m_table->editItem(m_table->item(m_table->currentIndex().row(), m_table->currentIndex().column()));
}

void Birthdays::deleteBirthday() {
    if (QMessageBox::question(this, Application::Name, tr("Are you want to delete birthday?")) != QMessageBox::Yes) {
        return;
    }

    int row = m_table->currentRow();
    Id id = m_table->item(row, int(Column::Id))->text().toInt();

    m_database->removeBirthday(id);
    m_table->removeRow(row);

    m_table->setCurrentCell(-1, 0);
}

void Birthdays::updateButtonsState() {
    const bool isRowSelected = m_table->currentRow() >= 0;
    m_editButton->setEnabled(isRowSelected);
    m_deleteButton->setEnabled(isRowSelected);
}

void Birthdays::onCellChanged(int row, int column) {
    Q_UNUSED(column)

    Birthday birthday;
    birthday.id = m_table->item(row, int(Column::Id))->text().toInt();
    birthday.date = QDate::fromString(m_table->item(row, int(Column::Date))->text(), Birthday::DateFormat);
    birthday.name = m_table->item(row, int(Column::Name))->text();

    m_database->updateBirthday(birthday);
    m_table->item(row, int(Column::Age))->setText(QString::number(age(birthday.date)));
    m_table->item(row, int(Column::DaysLeft))->setText(QString::number(daysToBirthday(birthday.date)));
}

void Birthdays::load() {
    m_table->setRowCount(0);
    const bool isBlocked = m_table->blockSignals(true);

    QDate date = m_todayCheckBox->isChecked() ? QDate::currentDate() : QDate();
    const auto birthdays = m_database->birthdays(date);

    for (const auto& birthday : birthdays) {
        addRow(birthday);
    }

    m_table->blockSignals(isBlocked);
}

void Birthdays::addRow(const Birthday& birthday) {
    m_table->insertRow(m_table->rowCount());
    const int lastRowIndex = m_table->rowCount() - 1;

    auto idItem = new QTableWidgetItem(birthday.id.toString());
    m_table->setItem(lastRowIndex, int(Column::Id), idItem);

    auto dateItem = new QTableWidgetItem(birthday.date.toString(Birthday::DateFormat));
    m_table->setItem(lastRowIndex, int(Column::Date), dateItem);

    auto nameItem = new QTableWidgetItem(birthday.name);
    m_table->setItem(lastRowIndex, int(Column::Name), nameItem);

    auto ageItem = new QTableWidgetItem(QString::number(age(birthday.date)));
    ageItem->setFlags(ageItem->flags() ^ Qt::ItemIsEditable);
    m_table->setItem(lastRowIndex, int(Column::Age), ageItem);

    auto daysLeftItem = new QTableWidgetItem(QString::number(daysToBirthday(birthday.date)));
    daysLeftItem->setFlags(daysLeftItem->flags() ^ Qt::ItemIsEditable);
    m_table->setItem(lastRowIndex, int(Column::DaysLeft), daysLeftItem);
}

int Birthdays::age(const QDate& birthday) {
    QDate today = QDate::currentDate();
    QDate birthdayThisYear(today.year(), birthday.month(), birthday.day());

    // Maybe birthday is February 29
    if (!birthdayThisYear.isValid()) {
        birthdayThisYear = QDate(today.year(), 3, 1); // Set to March 1
    }

    int result = QDate::currentDate().year() - birthday.year();

    // If your birthday hasn't passed yet
    if (today.dayOfYear() < birthdayThisYear.dayOfYear()) {
        result -= 1;
    }

    return result;
}

TableWidget* Birthdays::createTable() {
    QStringList labels = { "Id", tr("Date"), tr("Name"), tr("Age"), tr("Days left") };

    m_table = new TableWidget(labels);
    m_table->setSelectionBehavior(QAbstractItemView::SelectItems);
    m_table->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    m_table->horizontalHeader()->setSectionResizeMode(int(Column::Name), QHeaderView::ResizeMode::Stretch);
    m_table->setColumnHidden(int(Column::Id), true);

    auto dateDelegate = new DateDelegate(m_table);
    m_table->setItemDelegateForColumn(int(Column::Date), dateDelegate);

    connect(m_table, &QTableWidget::currentCellChanged, this, &Birthdays::updateButtonsState);
    connect(m_table, &QTableWidget::cellChanged, this, &Birthdays::onCellChanged);

    return m_table;
}

QVBoxLayout* Birthdays::createButtons() {
    auto addButton = new QPushButton(tr("Add"));
    connect(addButton, &QPushButton::clicked, this, &Birthdays::add);

    m_editButton = new QPushButton(tr("Edit"));
    m_editButton->setEnabled(false);
    connect(m_editButton, &QPushButton::clicked, this, &Birthdays::edit);

    m_deleteButton = new QPushButton(tr("Delete..."));
    m_deleteButton->setEnabled(false);
    connect(m_deleteButton, &QPushButton::clicked, this, &Birthdays::deleteBirthday);

    m_todayCheckBox = new QCheckBox(tr("Today"));
    connect(m_todayCheckBox, &QCheckBox::clicked, this, &Birthdays::load);

    auto buttonLayout = new QVBoxLayout;
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addWidget(m_todayCheckBox);
    buttonLayout->addStretch();

    return buttonLayout;
}

int Birthdays::daysToBirthday(const QDate& date) const {
    QDate today = QDate::currentDate();
    int years = today.year() - date.year();
    QDate next = date.addYears(years);

    if (next < today) {
        next = date.addYears(years + 1);
    }

    return today.daysTo(next);
}
