#include <iostream>

#include "Menu.h"
#include "Storage.h"
#include "TaskManager.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char* argv[]) {
#ifdef _WIN32
    // Që shkronjat ë dhe ç të shfaqen saktë në konsolën e Windows.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    const std::string dataFile = argc > 1 ? argv[1] : "data/tasks.csv";

    TaskManager manager;
    manager.setTasks(storage::loadTasks(dataFile));

    Menu menu(manager, dataFile, std::cin, std::cout);
    menu.run();
    return 0;
}
