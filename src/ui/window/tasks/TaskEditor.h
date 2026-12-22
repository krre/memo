#pragma once
#include "ui/dialog/StandardDialog.h"
#include "core/Id.h"

class QDateEdit;
class QLineEdit;
class QPlainTextEdit;
class QCheckBox;

class Database;

class TaskEditor : public StandardDialog {
    Q_OBJECT
public:
    TaskEditor(Id id, Database* database, QWidget* parent = nullptr);

private:
    void load(Id id);

    Id m_id = {};
    Database* m_database = nullptr;

    QDateEdit* m_dateEdit = nullptr;
    QLineEdit* m_initiatorEdit = nullptr;
    QLineEdit* m_nameEdit = nullptr;
    QPlainTextEdit* m_descriptionEdit = nullptr;
    QCheckBox* m_completedCheckBox = nullptr;
};
