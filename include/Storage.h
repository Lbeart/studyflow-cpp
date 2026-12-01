#pragma once

#include <string>
#include <vector>
#include "Task.h"

// Moduli i ruajtjes – përgjegjës: Fatlum Dërmaku (Issue: "Moduli Storage").
//
// Formati i skedarit (CSV, një detyrë për rresht):
//   id;title;course;deadline;priority;done
//   1;Raporti i Projektit 3;Veglat Bazë Softuerike;2026-12-15;high;0
namespace storage {

// Ruan detyrat në skedarin e dhënë. Kthen true nëse ruajtja pati sukses.
bool saveTasks(const std::string& path, const std::vector<Task>& tasks);

// Lexon detyrat nga skedari. Nëse skedari nuk ekziston, kthen listë bosh.
// Rreshtat e dëmtuar anashkalohen.
std::vector<Task> loadTasks(const std::string& path);

}  // namespace storage
