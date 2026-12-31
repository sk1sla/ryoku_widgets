#include "TaskManager.h"
#include "Task.h"
#include <iostream>
#include <array>
#include <cstddef>
#include <tuple>
#include <optional>
#include <algorithm>
#include <vector>
#include <fstream>
#include <exception>


TaskManager::TaskManager() {
    m_nextTaskId = 1;
}

std::optional<size_t> TaskManager::getTask(int taskId) const {
    for (size_t i = 0; i < m_tasks.size(); i++) {
        if (m_tasks[i].id == taskId) {
            return i;
        }
    }
    return std::nullopt;
}

int TaskManager::addTask(const std::string& title) {
    int id = m_nextTaskId;
    m_tasks.emplace_back(id, title);
    m_nextTaskId++;
    return id;
}

bool TaskManager::removeTask(int taskId) {
    std::optional<size_t> index = getTask(taskId);

    if (index) {
        m_tasks.erase(m_tasks.begin() + *index);
        return true;
    }
    return false;
}

const std::vector<Task>& TaskManager::getTasks() const {
    return m_tasks;
}

const std::vector<Task>& TaskManager::getSortedTasks() const {
    return m_sortedTasks;
}

bool TaskManager::changeStatus(int taskId, Status newStatus) {
    std::optional<size_t> index = getTask(taskId);

    if (index) {
        m_tasks[*index].status = newStatus;
        return true;
    }
    return false;
}

bool TaskManager::changeImportance(int taskId, Level newImportance) {
    std::optional<size_t> index = getTask(taskId);

    if (index) {
        m_tasks[*index].importance = newImportance;
        return true;
    }
    return false;
}

bool TaskManager::changeDifficulty(int taskId, Level newDifficulty) {
    std::optional<size_t> index = getTask(taskId);

    if (index) {
        m_tasks[*index].difficulty = newDifficulty;
        return true;
    }
    return false;
}

bool TaskManager::changeSize(int taskId, Level newSize) {
    std::optional<size_t> index = getTask(taskId);

    if (index) {
        m_tasks[*index].size = newSize;
        return true;
    }
    return false;
}

void TaskManager::setFilters(int importance, int difficulty, int size) {
    m_filters = {importance, difficulty, size};
}

void TaskManager::sortTasks(std::array<int, 3> filters) {
    std::vector<Task> result;

    // Шаг 1. Фильтрация: проверяем, есть ли хоть одно совпадение
    bool anyFilterActive = (filters[0] || filters[1] || filters[2]);

    for (const auto& task : m_tasks) {
        if (!anyFilterActive) {
            // Если фильтры {0, 0, 0} — берём все задачи
            result.push_back(task);
            continue;
        }

        bool matchImp  = filters[0] && (static_cast<int>(task.importance) > 0);
        bool matchDiff = filters[1] && (static_cast<int>(task.difficulty) > 0);
        bool matchSize = filters[2] && (static_cast<int>(task.size) > 0);

        // Проходит, если есть ХОТЯ БЫ ОДИН требуемый параметр (логическое ИЛИ)
        if (matchImp || matchDiff || matchSize) {
            result.push_back(task);
        }
    }

    // Шаг 2. Сортировка отобранных задач твоим способом
    std::stable_sort(result.begin(), result.end(), [filters](const Task& a, const Task& b) {
        return std::make_tuple(
            filters[0] ? static_cast<int>(a.importance) : 0,
            filters[1] ? static_cast<int>(a.difficulty) : 0,
            filters[2] ? static_cast<int>(a.size) : 0
        ) > std::make_tuple(
            filters[0] ? static_cast<int>(b.importance) : 0,
            filters[1] ? static_cast<int>(b.difficulty) : 0,
            filters[2] ? static_cast<int>(b.size) : 0
        );
    });

    m_sortedTasks = result;
}

bool TaskManager::save_to_file(const std::string &filename) const {
    std::ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }
    
    json tasks_array = json::array();
    for (size_t i = 0; i < m_tasks.size(); i++) {
        json task_obj;
        task_obj["id"] = m_tasks[i].id;
        task_obj["title"] = m_tasks[i].title;
        task_obj["status"] = m_tasks[i].status;
        task_obj["importance"] = m_tasks[i].importance;
        task_obj["difficulty"] = m_tasks[i].difficulty;
        task_obj["size"] = m_tasks[i].size;
        tasks_array.push_back(task_obj);
    }

    json sorted_tasks_array = json::array();
    for (size_t i = 0; i < m_sortedTasks.size(); i++) {
        json task_obj;
        task_obj["id"] = m_sortedTasks[i].id;
        task_obj["title"] = m_sortedTasks[i].title;
        task_obj["status"] = m_sortedTasks[i].status;
        task_obj["importance"] = m_sortedTasks[i].importance;
        task_obj["difficulty"] = m_sortedTasks[i].difficulty;
        task_obj["size"] = m_sortedTasks[i].size;
        sorted_tasks_array.push_back(task_obj);
    }

    json filt = json::array();
    for (size_t i = 0; i < m_filters.size(); i++) {
        filt.push_back(m_filters[i]);
    }

    json data;

    data["tasks"] = tasks_array;
    data["sortedTasks"] = sorted_tasks_array;
    data["filters"] = filt;
    data["nextTaskId"] = m_nextTaskId;
    
    file << data.dump(4);

    bool success = file.good();

    file.close();

    return success;
}

bool TaskManager::load_from_file(const std::string &filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    try {
        json j;
        file >> j;

        std::vector<Task> newTasks = j.at("tasks").get<std::vector<Task>>();
        std::vector<Task> newSortedTasks = j.at("sortedTasks").get<std::vector<Task>>();
        std::array<int, 3> newFilt = j.at("filters").get<std::array<int, 3>>();
        int newNextTaskId = j.at("nextTaskId").get<int>();

        m_tasks = newTasks;
        m_sortedTasks = newSortedTasks;
        m_filters = newFilt;
        m_nextTaskId = newNextTaskId;

        return true;
    }
    catch (const std::exception& e) {
        std::cerr << "Load error: " << e.what() << std::endl;

        return false;
    }

}