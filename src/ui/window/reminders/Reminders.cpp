#include "Reminders.h"

Reminders::Reminders(Database* database, Settings* settings) : StandardWindow(settings), m_database(database) {
    setWindowTitle(tr("Reminders"));
}

QString Reminders::settingsGroup() const {
    return "Reminders";
}
