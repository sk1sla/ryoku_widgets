
#include "TaskManager.h"
#include "Task.h"

#include <iostream>
#include <string>
#include <limits>
#include <array>

void printTask(const Task& task) {
    std::cout << "\nID: " << task.id
              << "\nTitle: " << task.title
              << "\nStatus: " << task.getStatusString(task.status)
              << "\nImportance: " << task.getLevelString(task.importance)
              << "\nDifficulty: " << task.getLevelString(task.difficulty)
              << "\nSize: " << task.getLevelString(task.size)
              << "\n-------------------------\n";
}

void printTasks(const std::vector<Task>& tasks) {
    if (tasks.empty()) {
        std::cout << "No tasks found.\n";
        return;
    }

    for (size_t i = 0; i < tasks.size(); i++) {
        printTask(tasks[i]);
    }
}

int main() {
    TaskManager manager;

    int choice = -1;

    while (choice != 0) {
        std::cout << "\n========== TODO MANAGER ==========\n"
                  << "1. Add task\n"
                  << "2. Remove task\n"
                  << "3. Change task status\n"
                  << "4. Change task importance\n"
                  << "5. Change task difficulty\n"
                  << "6. Change task size\n"
                  << "7. Show all tasks\n"
                  << "8. Sort tasks\n"
                  << "9. Show sorted tasks\n"
                  << "10. Save tasks\n"
                  << "11. Load tasks\n"
                  << "0. Exit\n"
                  << "Choose: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        int taskId;
        int value;
        std::string title;

        switch (choice) {
            case 1: {
                std::cout << "Enter task title: ";
                std::getline(std::cin, title);

                if (title.empty()) {
                    std::cout << "Title cannot be empty.\n";
                    break;
                }

                int id = manager.addTask(title);
                std::cout << "Task added. ID: " << id << '\n';
                break;
            }

            case 2: {
                std::cout << "Enter task ID: ";
                std::cin >> taskId;

                if (manager.removeTask(taskId)) {
                    std::cout << "Task removed.\n";
                } else {
                    std::cout << "Task not found.\n";
                }
                break;
            }

            case 3: {
                std::cout << "Enter task ID: ";
                std::cin >> taskId;

                std::cout << "0 - InProgress\n"
                          << "1 - Done\n"
                          << "Choose status: ";
                std::cin >> value;

                if (value < 0 || value > 1) {
                    std::cout << "Invalid status.\n";
                    break;
                }

                Status status = static_cast<Status>(value);

                if (manager.changeStatus(taskId, status)) {
                    std::cout << "Status changed.\n";
                } else {
                    std::cout << "Task not found.\n";
                }
                break;
            }

            case 4:
            case 5:
            case 6: {
                std::cout << "Enter task ID: ";
                std::cin >> taskId;

                std::cout << "0 - NoMatter\n"
                          << "1 - Low\n"
                          << "2 - Medium\n"
                          << "3 - High\n"
                          << "Choose level: ";
                std::cin >> value;

                if (value < 0 || value > 3) {
                    std::cout << "Invalid level.\n";
                    break;
                }

                Level level = static_cast<Level>(value);
                bool success = false;

                if (choice == 4) {
                    success = manager.changeImportance(taskId, level);
                } else if (choice == 5) {
                    success = manager.changeDifficulty(taskId, level);
                } else {
                    success = manager.changeSize(taskId, level);
                }

                if (success) {
                    std::cout << "Task parameter changed.\n";
                } else {
                    std::cout << "Task not found.\n";
                }
                break;
            }

            case 7: {
                std::cout << "\n========== ALL TASKS ==========\n";
                printTasks(manager.getTasks());
                break;
            }

            case 8: {
                std::array<int, 3> filters = {0, 0, 0};

                std::cout << "Sort by importance? (1 - yes, 0 - no): ";
                std::cin >> filters[0];

                std::cout << "Sort by difficulty? (1 - yes, 0 - no): ";
                std::cin >> filters[1];

                std::cout << "Sort by size? (1 - yes, 0 - no): ";
                std::cin >> filters[2];

                if (filters[0] < 0 || filters[0] > 1 ||
                    filters[1] < 0 || filters[1] > 1 ||
                    filters[2] < 0 || filters[2] > 1) {
                    std::cout << "Filters must be 0 or 1.\n";
                    break;
                }

                manager.setFilters(filters[0], filters[1], filters[2]);
                manager.sortTasks(filters);

                std::cout << "Tasks sorted.\n";
                break;
            }

            case 9: {
                std::cout << "\n========== SORTED TASKS ==========\n";
                printTasks(manager.getSortedTasks());
                break;
            }

            case 10: {
                std::string filename;

                std::cout << "Enter filename: ";
                std::getline(std::cin, filename);

                if (manager.save_to_file(filename)) {
                    std::cout << "Tasks saved.\n";
                } else {
                    std::cout << "Failed to save tasks.\n";
                }
                break;
            }

            case 11: {
                std::string filename;

                std::cout << "Enter filename: ";
                std::getline(std::cin, filename);

                if (manager.load_from_file(filename)) {
                    std::cout << "Tasks loaded.\n";
                } else {
                    std::cout << "Failed to load tasks.\n";
                }
                break;
            }

            case 0:
                std::cout << "Goodbye!\n";
                break;

            default:
                std::cout << "Unknown command.\n";
                break;
        }
    }

    return 0;
}
