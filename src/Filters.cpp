#include "Filters.h"

// TODO(Diar Kadriu): implemento filtrimin, kërkimin dhe renditjen e detyrave.
// Shiko Issue "Moduli Filters" për kriteret e pranimit.
// Deri atëherë, funksionet kthejnë listën e pandryshuar ose bosh që projekti të kompilohet.

namespace filters {

std::vector<Task> pending(const std::vector<Task>& tasks) { return tasks; }

std::vector<Task> completed(const std::vector<Task>& /*tasks*/) { return {}; }

std::vector<Task> byCourse(const std::vector<Task>& tasks, const std::string& /*course*/) {
    return tasks;
}

std::vector<Task> searchTitle(const std::vector<Task>& tasks, const std::string& /*keyword*/) {
    return tasks;
}

std::vector<Task> sortedByDeadline(const std::vector<Task>& tasks) { return tasks; }

std::vector<Task> sortedByPriority(const std::vector<Task>& tasks) { return tasks; }

}  // namespace filters
