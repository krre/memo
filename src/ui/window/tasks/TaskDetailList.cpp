#include "TaskDetailList.h"
#include "TaskEditor.h"
#include "database/Database.h"
#include "core/Application.h"
#include <QListWidget>
#include <QMenu>
#include <QMessageBox>
#include <QVBoxLayout>

TaskDetailList::TaskDetailList(Id groupId, Id initiatorId, CompletedFilter completedFilter, Database* database, Settings* settings)
    : StandardWindow(settings), m_groupId(groupId), m_initiatorId(initiatorId), m_completedFilter(completedFilter), m_database(database) {
    setWindowTitle(tr("Tasks Detail"));

    m_listWidget = new QListWidget;
    m_listWidget->setSpacing(5);
    m_listWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_listWidget, &QListWidget::customContextMenuRequested, this, &TaskDetailList::onCustomContextMenu);

    auto layout = new QVBoxLayout;
    layout->addWidget(m_listWidget);

    setLayout(layout);
    load();
}

QString TaskDetailList::settingsGroup() const {
    return "TaskDetailList";
}

void TaskDetailList::onCustomContextMenu(const QPoint& point) {
    if (m_listWidget->count() == 0) return;

    auto contextMenu = new QMenu(this);
    contextMenu->setAttribute(Qt::WA_DeleteOnClose);
    contextMenu->addAction(tr("Edit..."), this, &TaskDetailList::editTask);
    contextMenu->addAction(tr("Delete..."), this, &TaskDetailList::deleteTask);
    contextMenu->exec(mapToGlobal(point));
}

void TaskDetailList::editTask() {
    TaskEditor taskEditor(currentId(), m_database, this);

    if (taskEditor.exec() == QDialog::Accepted) {
        load();
        emit dataChanged();
    }
}

void TaskDetailList::deleteTask() {
    if (QMessageBox::question(this, Application::Name, tr("Are you want to delete task?")) != QMessageBox::Yes) {
        return;
    }

    m_database->deleteTask(currentId());
    auto item = m_listWidget->takeItem(m_listWidget->currentRow());
    delete item;

    emit dataChanged();
}

void TaskDetailList::load() {
    m_listWidget->clear();

    for (const auto& task : m_database->tasks()) {
        if (!testTask(m_groupId, m_initiatorId, m_completedFilter, task)) continue;

        QString label = task.date.toString(Task::DateFormat) + " - " + task.initiator + " (" + task.group + ")\n" +
                        task.name + " - " + (task.completed ? tr("Completed") : tr("Uncompleted"));

        if (!task.description.isEmpty()) {
            label += "\n====================================\n" + task.description;
        }

        auto item = new QListWidgetItem(label);
        item->setData(Qt::UserRole, task.id.value());

        m_listWidget->addItem(item);
    }

    m_listWidget->setCurrentRow(0);
}

Id TaskDetailList::currentId() const {
    return m_listWidget->item(m_listWidget->currentRow())->data(Qt::UserRole).toInt();
}
