#pragma once
#include "ui/dialog/StandardDialog.h"
#include "core/Id.h"

class ReminderEditor : public StandardDialog {
    Q_OBJECT
public:
    ReminderEditor(Id id, QWidget* parent = nullptr);

public slots:
    void accept() override;

private:
    Id m_id = {};
};
