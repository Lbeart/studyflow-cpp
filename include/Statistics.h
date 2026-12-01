#pragma once

#include <cstddef>
#include <map>
#include <string>
#include <vector>
#include "Task.h"

// Moduli i statistikave – përgjegjës: Feston Rudari (Issue: "Moduli Statistics").
namespace stats {

struct Summary {
    std::size_t total = 0;
    std::size_t done = 0;
    std::size_t pending = 0;
    std::size_t highPriorityPending = 0;
    double completionRate = 0.0;  // 0.0 – 100.0
};

// Llogarit përmbledhjen e detyrave.
Summary summarize(const std::vector<Task>& tasks);

// Numri i detyrave për secilën lëndë.
std::map<std::string, std::size_t> countByCourse(const std::vector<Task>& tasks);

// Raport tekstual i formatuar për t'u shfaqur në konsolë.
std::string formatReport(const std::vector<Task>& tasks);

}  // namespace stats
