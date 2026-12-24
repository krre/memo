#include "TaskInitiators.h"

TaskInitiators::TaskInitiators(Database* database, Settings* settings) : StandardWindow(settings), m_database(database) {
    setWindowTitle(tr("Task Initiators"));
}

QString TaskInitiators::settingsGroup() const {
    return "TaskInitiators";
}
