#include <iostream>

#include "TaskManager.h"

// Pikë hyrëse e përkohshme – menyja e plotë shtohet në feature/menu-ui.
int main() {
    TaskManager manager;
    manager.addTask("Projekti 4 – GitHub", "Veglat Bazë Softuerike", "2026-12-22", Priority::High);
    for (const Task& t : manager.getAll()) {
        std::cout << t.getId() << ". " << t.getTitle() << " (" << t.getDeadline() << ")\n";
    }
    return 0;
}
