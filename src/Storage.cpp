#include "Storage.h"

// TODO(Fatlum Dërmaku): implemento ruajtjen dhe leximin e detyrave në skedar CSV.
// Shiko Issue "Moduli Storage" për kriteret e pranimit.
// Deri atëherë, këto funksione nuk ruajnë asgjë që projekti të kompilohet.

namespace storage {

bool saveTasks(const std::string& /*path*/, const std::vector<Task>& /*tasks*/) {
    return false;
}

std::vector<Task> loadTasks(const std::string& /*path*/) {
    return {};
}

}  // namespace storage
