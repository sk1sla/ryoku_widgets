#pragma once

#include <string>
#include "json.hpp"

enum class Status {
    InProgress,
    Done
};

enum class Level {
    NoMatter,
    Low,
    Medium,
    High
};

struct Task {
    int id;
    std::string title;
    Status status = Status::InProgress;
    Level importance = Level::NoMatter;
    Level difficulty = Level::NoMatter;
    Level size = Level::NoMatter;

    Task() = default;
    Task(int id, std::string title): id(id), title(title) {};

    std::string getStatusString(Status status) const {
        switch (status) {
            case Status::InProgress: return "InProgress";
            case Status::Done: return "Done";
            default: return "Unknown";        
        }
    }

    std::string getLevelString(Level level) const {
        switch (level) {
            case Level::NoMatter: return "NoMatter";
            case Level::Low: return "Low";
            case Level::Medium: return "Medium";
            case Level::High: return "High";
            default: return "Unknown";
        }
    }
};

inline void to_json(nlohmann::json& j, const Task& t) {
    j = nlohmann::json {
        {"id", t.id},
        {"title", t.title},
        {"status", t.status},
        {"importance", t.importance},
        {"difficulty", t.difficulty},
        {"size", t.size}
    };
}

inline void from_json(const nlohmann::json& j, Task& t) {
    j.at("id").get_to(t.id);
    j.at("title").get_to(t.title);
    j.at("status").get_to(t.status);
    j.at("importance").get_to(t.importance);
    j.at("difficulty").get_to(t.difficulty);
    j.at("size").get_to(t.size);
}