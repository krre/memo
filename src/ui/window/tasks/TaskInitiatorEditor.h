#pragma once
#include "ui/dialog/StandardDialog.h"
#include "core/Id.h"

class QLineEdit;
class QComboBox;

class Database;

class TaskInitiatorEditor : public StandardDialog {
    Q_OBJECT
public:
    TaskInitiatorEditor(Id id, Database* database, QWidget* parent = nullptr);

public slots:
    void accept() override;

private:
    void load(Id id);

    Id m_id = {};
    Database* m_database = nullptr;

    QComboBox* m_groupComboBox = nullptr;
    QLineEdit* m_nameEdit = nullptr;
};
