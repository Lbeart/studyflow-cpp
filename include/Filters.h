#pragma once

#include <string>
#include <vector>
#include "Task.h"

// Moduli i kërkimit, filtrimit dhe renditjes – përgjegjës: Diar Kadriu (Issue: "Moduli Filters").
namespace filters {

// Detyrat që nuk janë kryer ende.
std::vector<Task> pending(const std::vector<Task>& tasks);

// Detyrat e kryera.
std::vector<Task> completed(const std::vector<Task>& tasks);

// Detyrat e një lënde (krahasim pa dallim shkronjash të mëdha/të vogla).
std::vector<Task> byCourse(const std::vector<Task>& tasks, const std::string& course);

// Detyrat titulli i të cilave përmban fjalën kyçe (pa dallim shkronjash të mëdha/të vogla).
std::vector<Task> searchTitle(const std::vector<Task>& tasks, const std::string& keyword);

// Renditja sipas afatit (më i afërti i pari).
std::vector<Task> sortedByDeadline(const std::vector<Task>& tasks);

// Renditja sipas prioritetit (Lartë → E ulët), pastaj sipas afatit.
std::vector<Task> sortedByPriority(const std::vector<Task>& tasks);

}  // namespace filters
