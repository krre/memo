#include "TaskDetailList.h"

TaskDetailList::TaskDetailList(Database* database, Settings* settings) : StandardWindow(settings) {
    setWindowTitle(tr("Tasks Detail"));
}

QString TaskDetailList::settingsGroup() const {
    return "TaskDetailList";
}
