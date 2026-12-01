#include "Statistics.h"

// TODO(Feston Rudari): implemento llogaritjen e statistikave dhe raportin.
// Shiko Issue "Moduli Statistics" për kriteret e pranimit.
// Deri atëherë, funksionet kthejnë vlera bosh që projekti të kompilohet.

namespace stats {

Summary summarize(const std::vector<Task>& tasks) {
    Summary s;
    s.total = tasks.size();
    return s;
}

std::map<std::string, std::size_t> countByCourse(const std::vector<Task>& /*tasks*/) {
    return {};
}

std::string formatReport(const std::vector<Task>& /*tasks*/) {
    return "Statistikat nuk janë implementuar ende.\n";
}

}  // namespace stats
