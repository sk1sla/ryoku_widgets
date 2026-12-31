#pragma once

#include <optional>
#include <string>
#include <vector>
#include <array>
#include "Task.h"

using json = nlohmann::ordered_json;

class TaskManager {
public:
    TaskManager();

    std::optional<size_t> getTask(int taskId) const;

    int addTask(const std::string& title);
    bool removeTask(int taskId);
    const std::vector<Task>& getTasks () const;
    const std::vector<Task>& getSortedTasks () const;

    bool changeStatus(int taskId, Status newStatus);
    bool changeImportance(int taskId, Level newImportance);
    bool changeDifficulty(int taskId, Level newDifficulty);
    bool changeSize(int taskId, Level newSize);

    void setFilters(int importance, int difficulty, int size);
    void sortTasks(std::array<int, 3> filters);

    bool save_to_file(const std::string& filename) const;
    bool load_from_file(const std::string& filename);

private:

    std::vector<Task> m_tasks;
    std::array<int, 3> m_filters;
    std::vector<Task> m_sortedTasks;

    int m_nextTaskId = 1;

};