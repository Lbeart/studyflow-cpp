#include "TaskManager.h"

#include <algorithm>
#include <utility>

int TaskManager::addTask(const std::string& title, const std::string& course,
                         const std::string& deadline, Priority priority) {
    // Konstruktori i Task validon titullin dhe datën (hedh std::invalid_argument).
    tasks_.emplace_back(nextId_, title, course, deadline, priority);
    return nextId_++;
}

bool TaskManager::removeTask(int id) {
    const auto it = std::find_if(tasks_.begin(), tasks_.end(),
                                 [id](const Task& t) { return t.getId() == id; });
    if (it == tasks_.end()) return false;
    tasks_.erase(it);
    return true;
}

bool TaskManager::markDone(int id) {
    Task* task = findById(id);
    if (task == nullptr) return false;
    task->markDone();
    return true;
}

Task* TaskManager::findById(int id) {
    for (Task& t : tasks_) {
        if (t.getId() == id) return &t;
    }
    return nullptr;
}

const Task* TaskManager::findById(int id) const {
    for (const Task& t : tasks_) {
        if (t.getId() == id) return &t;
    }
    return nullptr;
}

void TaskManager::setTasks(std::vector<Task> tasks) {
    tasks_ = std::move(tasks);
    int maxId = 0;
    for (const Task& t : tasks_) maxId = std::max(maxId, t.getId());
    nextId_ = maxId + 1;
}
