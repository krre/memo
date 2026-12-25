#pragma once
#include "ui/dialog/StandardDialog.h"
#include "core/Id.h"

class QDateEdit;
class QComboBox;
class QLineEdit;
class QPlainTextEdit;
class QCheckBox;

class Database;

class TaskEditor : public StandardDialog {
    Q_OBJECT
public:
    TaskEditor(Id id, Database* database, QWidget* parent = nullptr);

public slots:
    void accept() override;

private slots:
    void changeInitiatorGroup(int index);

private:
    void load(Id id);

    Id m_id = {};
    Database* m_database = nullptr;

    QDateEdit* m_dateEdit = nullptr;
    QComboBox* m_groupComboBox = nullptr;
    QComboBox* m_initiatorComboBox = nullptr;
    QLineEdit* m_nameEdit = nullptr;
    QPlainTextEdit* m_descriptionEdit = nullptr;
    QCheckBox* m_completedCheckBox = nullptr;
};
