// Teste të thjeshta pa librari të jashtme.
// Çdo modul shton testet e veta në këtë skedar (ose në skedar të ri në tests/).
#include <iostream>
#include <stdexcept>
#include <string>

#include "Task.h"
#include "TaskManager.h"

static int failures = 0;
static int checks = 0;

#define CHECK(cond)                                                                   \
    do {                                                                              \
        ++checks;                                                                     \
        if (!(cond)) {                                                                \
            ++failures;                                                               \
            std::cerr << "DËSHTOI: " #cond " (" << __FILE__ << ":" << __LINE__ << ")\n"; \
        }                                                                             \
    } while (0)

template <typename F>
static bool throwsInvalidArgument(F f) {
    try {
        f();
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

static void testDates() {
    CHECK(isValidDate("2026-12-15"));
    CHECK(isValidDate("2028-02-29"));   // vit i brishtë
    CHECK(!isValidDate("2026-02-29"));  // jo vit i brishtë
    CHECK(!isValidDate("2026-13-01"));
    CHECK(!isValidDate("15-12-2026"));
    CHECK(!isValidDate("2026-1-5"));
    CHECK(!isValidDate(""));
}

static void testPriority() {
    CHECK(priorityFromString("high") == Priority::High);
    CHECK(priorityFromString(" 1 ") == Priority::Low);
    CHECK(priorityFromString("MEDIUM") == Priority::Medium);
    CHECK(throwsInvalidArgument([] { priorityFromString("urgjent"); }));
    CHECK(priorityToCode(Priority::High) == "high");
}

static void testTaskManager() {
    TaskManager m;
    const int a = m.addTask("Raporti i Projektit 3", "Veglat Bazë Softuerike", "2026-12-15", Priority::High);
    const int b = m.addTask("Ushtrimet", "Matematikë 2", "2026-12-02", Priority::Medium);
    CHECK(a == 1);
    CHECK(b == 2);
    CHECK(m.size() == 2);

    CHECK(m.markDone(a));
    CHECK(m.findById(a)->isDone());
    CHECK(!m.markDone(99));

    CHECK(m.removeTask(b));
    CHECK(!m.removeTask(b));
    CHECK(m.size() == 1);

    CHECK(throwsInvalidArgument([&] { m.addTask("   ", "X", "2026-12-01", Priority::Low); }));
    CHECK(throwsInvalidArgument([&] { m.addTask("Detyrë", "X", "2026-99-01", Priority::Low); }));
    CHECK(m.size() == 1);

    // setTasks duhet ta vazhdojë numërimin e ID-ve pas ID-së më të madhe.
    m.setTasks({Task(7, "A", "X", "2026-12-01", Priority::Low)});
    CHECK(m.addTask("B", "X", "2026-12-01", Priority::Low) == 8);
}

int main() {
    testDates();
    testPriority();
    testTaskManager();

    std::cout << checks - failures << "/" << checks << " kontrolle kaluan.\n";
    return failures == 0 ? 0 : 1;
}
