#pragma once

#include <iosfwd>
#include <string>
#include "TaskManager.h"

// Ndërfaqja në konsolë – lidh të gjitha modulet (TaskManager, Storage, Filters, Statistics).
class Menu {
public:
    Menu(TaskManager& manager, std::string dataFile, std::istream& in, std::ostream& out);

    // Nis ciklin kryesor të menysë. Kthehet kur përdoruesi zgjedh "0 – Dil".
    void run();

private:
    void printMenu() const;
    void addTask();
    void listTasks() const;
    void completeTask();
    void deleteTask();
    void searchAndFilter() const;
    void showStatistics() const;
    void save() const;

    void printTasks(const std::vector<Task>& tasks) const;
    std::string readLine(const std::string& prompt) const;
    int readInt(const std::string& prompt) const;

    TaskManager& manager_;
    std::string dataFile_;
    std::istream& in_;
    std::ostream& out_;
};
