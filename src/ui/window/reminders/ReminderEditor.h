#pragma once
#include "ui/dialog/StandardDialog.h"
#include "core/Id.h"

class QLineEdit;
class QCheckBox;
class QComboBox;
class QDateTimeEdit;

class Database;

class ReminderEditor : public StandardDialog {
    Q_OBJECT
public:
    ReminderEditor(Id id, Database* database, QWidget* parent = nullptr);

public slots:
    void accept() override;

private:
    void load(Id id);
    QVector<int> daysToList(const QString& days, int digits) const;
    QString listToDays(const QVector<int>& list, int digits) const;

    Id m_id = {};
    Database* m_database = nullptr;

    QLineEdit* m_nameLineEdit = nullptr;
    QCheckBox* m_enabledCheckBox = nullptr;
    QComboBox* m_modeComboBox = nullptr;
    QDateTimeEdit* m_termDateTimeEdit = nullptr;
    QLineEdit* m_daysOfMonthLineEdit = nullptr;
    QLineEdit* m_daysOfWeekLineEdit = nullptr;
};
