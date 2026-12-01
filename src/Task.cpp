#include "Task.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <utility>

std::string priorityToString(Priority p) {
    switch (p) {
        case Priority::Low:    return "E ulët";
        case Priority::Medium: return "Mesatare";
        case Priority::High:   return "Lartë";
    }
    return "?";
}

std::string priorityToCode(Priority p) {
    switch (p) {
        case Priority::Low:    return "low";
        case Priority::Medium: return "medium";
        case Priority::High:   return "high";
    }
    return "medium";
}

Priority priorityFromString(const std::string& s) {
    std::string v;
    for (char c : s) {
        if (!std::isspace(static_cast<unsigned char>(c))) {
            v += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
    }
    if (v == "low" || v == "1")    return Priority::Low;
    if (v == "medium" || v == "2") return Priority::Medium;
    if (v == "high" || v == "3")   return Priority::High;
    throw std::invalid_argument("Prioritet i panjohur: " + s);
}

bool isValidDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
    for (std::size_t i = 0; i < date.size(); ++i) {
        if (i == 4 || i == 7) continue;
        if (!std::isdigit(static_cast<unsigned char>(date[i]))) return false;
    }
    const int year = std::stoi(date.substr(0, 4));
    const int month = std::stoi(date.substr(5, 2));
    const int day = std::stoi(date.substr(8, 2));
    if (year < 1900 || month < 1 || month > 12 || day < 1) return false;

    static const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    const int maxDay = (month == 2 && leap) ? 29 : daysInMonth[month - 1];
    return day <= maxDay;
}

namespace {
std::string requireNotEmpty(std::string value, const char* field) {
    const bool blank = std::all_of(value.begin(), value.end(),
                                   [](unsigned char c) { return std::isspace(c); });
    if (blank) throw std::invalid_argument(std::string(field) + " nuk mund të jetë bosh");
    return value;
}

std::string requireValidDate(std::string value) {
    if (!isValidDate(value)) {
        throw std::invalid_argument("Data duhet të jetë në formatin YYYY-MM-DD: " + value);
    }
    return value;
}
}  // namespace

Task::Task(int id, std::string title, std::string course, std::string deadline,
           Priority priority, bool done)
    : id_(id),
      title_(requireNotEmpty(std::move(title), "Titulli")),
      course_(std::move(course)),
      deadline_(requireValidDate(std::move(deadline))),
      priority_(priority),
      done_(done) {}

void Task::setTitle(const std::string& title) { title_ = requireNotEmpty(title, "Titulli"); }

void Task::setCourse(const std::string& course) { course_ = course; }

void Task::setDeadline(const std::string& deadline) { deadline_ = requireValidDate(deadline); }
