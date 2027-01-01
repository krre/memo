#pragma once
#include "core/Id.h"
#include "core/Model.h"

enum class CompletedFilter {
    All,
    Uncompleted,
    Completed
};

static inline bool testTask(Id groupId, Id initiatorId, CompletedFilter completedFilter, const Task& task) {
    if ((groupId == 0 || groupId == task.groupId)
        && (initiatorId == 0 || initiatorId == task.initiatorId)
        && (completedFilter == CompletedFilter::All
            || (completedFilter == CompletedFilter::Uncompleted && !task.completed)
            || (completedFilter == CompletedFilter::Completed && task.completed))) {
        return true;
    }

    return false;
}
