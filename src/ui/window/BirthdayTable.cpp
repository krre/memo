#include "BirthdayTable.h"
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

BirthdayTable::BirthdayTable(Database* database, Settings* settings) : StandardWindow(settings), m_database(database) {
    setWindowTitle(tr("Birthdays"));

    auto horizontalLayout = new QHBoxLayout;
    horizontalLayout->addWidget(createTable());
    horizontalLayout->addLayout(createButtons());

    setLayout(horizontalLayout);
    load();
}

void BirthdayTable::showToday() {
    m_todayCheckBox->setChecked(true);
    load();
}

QString BirthdayTable::settingsGroup() const {
    return "Birthdays";
}

void BirthdayTable::add() {
    Birthday birthday;
    birthday.date = QDate::currentDate();

    Id id = m_database->insertBirthday(birthday);

    const bool isBlocked = m_table->blockSignals(true);
    addRow(Birthday(id.value(), birthday.date, ""));
    m_table->blockSignals(isBlocked);
}

void BirthdayTable::edit() {
    m_table->editItem(m_table->item(m_table->currentIndex().row(), m_table->currentIndex().column()));
}

void BirthdayTable::deleteBirthday() {
    if (QMessageBox::question(this, Application::Name, tr("Are you want to delete birthday?")) != QMessageBox::Yes) {
        return;
    }

    int row = m_table->currentRow();
    Id id = m_table->item(row, int(Column::Id))->text().toInt();

    m_database->deleteBirthday(id);
    m_table->removeRow(row);

    m_table->setCurrentCell(-1, 0);
}

void BirthdayTable::updateButtonsState() {
    const bool isRowSelected = m_table->currentRow() >= 0;
    m_editButton->setEnabled(isRowSelected);
    m_deleteButton->setEnabled(isRowSelected);
}

void BirthdayTable::onCellChanged(int row, int column) {
    Q_UNUSED(column)

    Birthday birthday;
    birthday.id = m_table->item(row, int(Column::Id))->text().toInt();
    birthday.date = QDate::fromString(m_table->item(row, int(Column::Date))->text(), Birthday::DateFormat);
    birthday.name = m_table->item(row, int(Column::Name))->text();

    m_database->updateBirthday(birthday);
    m_table->item(row, int(Column::Age))->setText(QString::number(age(birthday.date)));
    m_table->item(row, int(Column::DaysLeft))->setText(QString::number(daysToBirthday(birthday.date)));
}

void BirthdayTable::load() {
    m_table->setRowCount(0);
    const bool isBlocked = m_table->blockSignals(true);

    QDate date = m_todayCheckBox->isChecked() ? QDate::currentDate() : QDate();
    const auto birthdays = m_database->birthdays(date);

    for (const auto& birthday : birthdays) {
        addRow(birthday);
    }

    m_table->blockSignals(isBlocked);
}

void BirthdayTable::addRow(const Birthday& birthday) {
    m_table->insertRow(m_table->rowCount());
    const int lastRowIndex = m_table->rowCount() - 1;

    m_table->setItem(lastRowIndex, int(Column::Id), new IdTableWidgetItem(birthday.id));
    m_table->setItem(lastRowIndex, int(Column::Date), new DateTableWidgetItem(birthday.date));
    m_table->setItem(lastRowIndex, int(Column::Name), new QTableWidgetItem(birthday.name));
    m_table->setItem(lastRowIndex, int(Column::Age), new ReadOnlyTableWidgetItem(QString::number(age(birthday.date))));
    m_table->setItem(lastRowIndex, int(Column::DaysLeft), new ReadOnlyTableWidgetItem(QString::number(daysToBirthday(birthday.date))));
}

int BirthdayTable::age(const QDate& birthday) {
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

TableWidget* BirthdayTable::createTable() {
    QStringList labels = { "Id", tr("Date"), tr("Name"), tr("Age"), tr("Days left") };

    m_table = new TableWidget(labels);
    m_table->setSelectionBehavior(QAbstractItemView::SelectItems);
    m_table->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    m_table->horizontalHeader()->setSectionResizeMode(int(Column::Name), QHeaderView::ResizeMode::Stretch);
    m_table->setColumnHidden(int(Column::Id), true);

    auto dateDelegate = new DateDelegate(m_table);
    m_table->setItemDelegateForColumn(int(Column::Date), dateDelegate);

    connect(m_table, &QTableWidget::currentCellChanged, this, &BirthdayTable::updateButtonsState);
    connect(m_table, &QTableWidget::cellChanged, this, &BirthdayTable::onCellChanged);

    return m_table;
}

QVBoxLayout* BirthdayTable::createButtons() {
    auto addButton = new QPushButton(tr("Add"));
    connect(addButton, &QPushButton::clicked, this, &BirthdayTable::add);

    m_editButton = new QPushButton(tr("Edit"));
    m_editButton->setEnabled(false);
    connect(m_editButton, &QPushButton::clicked, this, &BirthdayTable::edit);

    m_deleteButton = new QPushButton(tr("Delete..."));
    m_deleteButton->setEnabled(false);
    connect(m_deleteButton, &QPushButton::clicked, this, &BirthdayTable::deleteBirthday);

    m_todayCheckBox = new QCheckBox(tr("Today"));
    connect(m_todayCheckBox, &QCheckBox::clicked, this, &BirthdayTable::load);

    auto buttonLayout = new QVBoxLayout;
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addWidget(m_todayCheckBox);
    buttonLayout->addStretch();

    return buttonLayout;
}

int BirthdayTable::daysToBirthday(const QDate& date) const {
    QDate today = QDate::currentDate();
    int years = today.year() - date.year();
    QDate next = date.addYears(years);

    if (next < today) {
        next = date.addYears(years + 1);
    }

    return today.daysTo(next);
}
