#pragma once

#include <string>

// Prioriteti i një detyre.
enum class Priority { Low = 0, Medium = 1, High = 2 };

// Kthen emrin e prioritetit në shqip ("E ulët", "Mesatare", "Lartë").
std::string priorityToString(Priority p);

// Kthen kodin e shkurtër të prioritetit ("low", "medium", "high") – përdoret për ruajtje në skedar.
std::string priorityToCode(Priority p);

// Lexon prioritetin nga kodi ("low"/"medium"/"high") ose nga numri ("1"/"2"/"3").
// Hedh std::invalid_argument nëse vlera nuk njihet.
Priority priorityFromString(const std::string& s);

// Kontrollon nëse data është në formatin YYYY-MM-DD dhe është datë reale (p.sh. 2026-02-30 nuk lejohet).
bool isValidDate(const std::string& date);

// Një detyrë e studentit (p.sh. projekt, provim, ushtrime).
class Task {
public:
    Task(int id, std::string title, std::string course, std::string deadline,
         Priority priority, bool done = false);

    int getId() const { return id_; }
    const std::string& getTitle() const { return title_; }
    const std::string& getCourse() const { return course_; }
    const std::string& getDeadline() const { return deadline_; }
    Priority getPriority() const { return priority_; }
    bool isDone() const { return done_; }

    void setTitle(const std::string& title);
    void setCourse(const std::string& course);
    void setDeadline(const std::string& deadline);
    void setPriority(Priority priority) { priority_ = priority; }
    void markDone() { done_ = true; }
    void markPending() { done_ = false; }

private:
    int id_;
    std::string title_;
    std::string course_;
    std::string deadline_;  // YYYY-MM-DD
    Priority priority_;
    bool done_;
};
