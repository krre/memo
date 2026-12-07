#pragma once
#include "ui/dialog/StandardDialog.h"
#include "core/Id.h"

class QLineEdit;
class QCheckBox;
class QComboBox;
class QDateTimeEdit;
class QHBoxLayout;

class Database;

class ReminderEditor : public StandardDialog {
    Q_OBJECT
public:
    ReminderEditor(Id id, Database* database, QWidget* parent = nullptr);

public slots:
    void accept() override;

private:
    void load(Id id);
    QList<int> monthToList() const;
    void listToMonth(const QList<int>& list) const;

    QList<int> weekToList() const;
    void listToWeek(const QList<int> list);

    Id m_id = {};
    Database* m_database = nullptr;

    QLineEdit* m_nameLineEdit = nullptr;
    QCheckBox* m_enabledCheckBox = nullptr;
    QComboBox* m_modeComboBox = nullptr;
    QDateTimeEdit* m_termDateTimeEdit = nullptr;
    QLineEdit* m_daysOfMonthLineEdit = nullptr;
    QHBoxLayout* m_weekLayout = nullptr;
};
