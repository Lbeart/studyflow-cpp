#include "Menu.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "Filters.h"
#include "Statistics.h"
#include "Storage.h"

Menu::Menu(TaskManager& manager, std::string dataFile, std::istream& in, std::ostream& out)
    : manager_(manager), dataFile_(std::move(dataFile)), in_(in), out_(out) {}

void Menu::run() {
    out_ << "\n=== StudyFlow – Menaxheri i detyrave për studentë ===\n";
    while (true) {
        printMenu();
        const int choice = readInt("Zgjedhja: ");
        if (!in_) {  // EOF – p.sh. kur hyrja vjen nga një skedar
            save();
            return;
        }
        switch (choice) {
            case 1: addTask(); break;
            case 2: listTasks(); break;
            case 3: completeTask(); break;
            case 4: deleteTask(); break;
            case 5: searchAndFilter(); break;
            case 6: showStatistics(); break;
            case 7: save(); break;
            case 0:
                save();
                out_ << "Mirupafshim!\n";
                return;
            default:
                out_ << "Zgjedhje e pavlefshme. Provo përsëri.\n";
        }
    }
}

void Menu::printMenu() const {
    out_ << "\n1) Shto detyrë\n"
            "2) Listo detyrat\n"
            "3) Shëno detyrë si të kryer\n"
            "4) Fshi detyrë\n"
            "5) Kërko / filtro / rendit\n"
            "6) Statistikat\n"
            "7) Ruaj\n"
            "0) Dil\n";
}

void Menu::addTask() {
    const std::string title = readLine("Titulli: ");
    const std::string course = readLine("Lënda: ");
    const std::string deadline = readLine("Afati (YYYY-MM-DD): ");
    const std::string prio = readLine("Prioriteti (1 = E ulët, 2 = Mesatare, 3 = Lartë): ");
    try {
        const int id = manager_.addTask(title, course, deadline, priorityFromString(prio));
        out_ << "Detyra u shtua me ID " << id << ".\n";
    } catch (const std::invalid_argument& e) {
        out_ << "Gabim: " << e.what() << "\n";
    }
}

void Menu::listTasks() const {
    if (manager_.size() == 0) {
        out_ << "Nuk ka detyra ende.\n";
        return;
    }
    printTasks(manager_.getAll());
}

void Menu::completeTask() {
    const int id = readInt("ID e detyrës: ");
    out_ << (manager_.markDone(id) ? "Detyra u shënua si e kryer.\n"
                                   : "Nuk u gjet detyrë me këtë ID.\n");
}

void Menu::deleteTask() {
    const int id = readInt("ID e detyrës: ");
    out_ << (manager_.removeTask(id) ? "Detyra u fshi.\n" : "Nuk u gjet detyrë me këtë ID.\n");
}

void Menu::searchAndFilter() const {
    out_ << "a) Të pakryera  b) Të kryera  c) Sipas lëndës  d) Kërko në titull\n"
            "e) Rendit sipas afatit  f) Rendit sipas prioritetit\n";
    const std::string opt = readLine("Opsioni: ");
    const auto& all = manager_.getAll();
    std::vector<Task> result;
    if (opt == "a") result = filters::pending(all);
    else if (opt == "b") result = filters::completed(all);
    else if (opt == "c") result = filters::byCourse(all, readLine("Lënda: "));
    else if (opt == "d") result = filters::searchTitle(all, readLine("Fjala kyçe: "));
    else if (opt == "e") result = filters::sortedByDeadline(all);
    else if (opt == "f") result = filters::sortedByPriority(all);
    else {
        out_ << "Opsion i pavlefshëm.\n";
        return;
    }
    if (result.empty()) out_ << "Asnjë rezultat.\n";
    else printTasks(result);
}

void Menu::showStatistics() const { out_ << stats::formatReport(manager_.getAll()); }

void Menu::save() const {
    if (storage::saveTasks(dataFile_, manager_.getAll())) {
        out_ << "Detyrat u ruajtën në " << dataFile_ << ".\n";
    } else {
        out_ << "Kujdes: detyrat nuk u ruajtën.\n";
    }
}

void Menu::printTasks(const std::vector<Task>& tasks) const {
    out_ << std::left << std::setw(5) << "ID" << std::setw(4) << "" << std::setw(32) << "Titulli"
         << std::setw(26) << "Lënda" << std::setw(12) << "Afati" << "Prioriteti\n";
    out_ << std::string(90, '-') << "\n";
    for (const Task& t : tasks) {
        out_ << std::left << std::setw(5) << t.getId() << std::setw(4) << (t.isDone() ? "[x]" : "[ ]")
             << std::setw(32) << t.getTitle().substr(0, 30) << std::setw(26)
             << t.getCourse().substr(0, 24) << std::setw(12) << t.getDeadline()
             << priorityToString(t.getPriority()) << "\n";
    }
}

std::string Menu::readLine(const std::string& prompt) const {
    out_ << prompt;
    std::string line;
    std::getline(in_, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return line;
}

int Menu::readInt(const std::string& prompt) const {
    const std::string line = readLine(prompt);
    try {
        return std::stoi(line);
    } catch (const std::exception&) {
        return -1;
    }
}
