#include "TaskDetailList.h"
#include "database/Database.h"
#include <QListWidget>
#include <QVBoxLayout>

TaskDetailList::TaskDetailList(Id groupId, Id initiatorId, CompletedFilter completedFilter, Database* database, Settings* settings) : StandardWindow(settings) {
    setWindowTitle(tr("Tasks Detail"));

    auto listWidget = new QListWidget;
    listWidget->setSpacing(5);

    for (const auto& task : database->tasks()) {
        if (!testTask(groupId, initiatorId, completedFilter, task)) continue;

        QString label = task.date.toString(Task::DateFormat) + " - " + task.initiator + " (" + task.group + ")\n" +
                        task.name + " - " + (task.completed ? tr("Completed") : tr("Uncompleted"));

        if (!task.description.isEmpty()) {
            label += "\n====================================\n" + task.description;
        }

        listWidget->addItem(label);
    }

    listWidget->setCurrentRow(0);

    auto layout = new QVBoxLayout;
    layout->addWidget(listWidget);

    setLayout(layout);
}

QString TaskDetailList::settingsGroup() const {
    return "TaskDetailList";
}
