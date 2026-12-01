#pragma once

#include <vector>
#include <string>
#include "Task.h"

// Mban listën e detyrave në memorie dhe ofron operacionet bazë (CRUD).
class TaskManager {
public:
    // Shton një detyrë të re dhe kthen ID-në e saj.
    // Hedh std::invalid_argument nëse titulli është bosh ose data nuk është valide.
    int addTask(const std::string& title, const std::string& course,
                const std::string& deadline, Priority priority);

    // Fshin detyrën me ID-në e dhënë. Kthen false nëse nuk ekziston.
    bool removeTask(int id);

    // Shënon detyrën si të kryer. Kthen false nëse nuk ekziston.
    bool markDone(int id);

    // Kthen pointer te detyra ose nullptr nëse nuk ekziston.
    Task* findById(int id);
    const Task* findById(int id) const;

    const std::vector<Task>& getAll() const { return tasks_; }
    std::size_t size() const { return tasks_.size(); }

    // Zëvendëson të gjitha detyrat (p.sh. pas leximit nga skedari).
    void setTasks(std::vector<Task> tasks);

private:
    std::vector<Task> tasks_;
    int nextId_ = 1;
};
