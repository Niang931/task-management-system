#include "services/TaskService.hpp"
#include <algorithm>
#include <stdexcept>
#include <cctype>
#include <utility>
using namespace std;

int TaskService::createTask(
    const string& title,
    const string& description,
    Priority priority,
    const string& dueDate
) {
    Task task(nextId, title, description, priority, dueDate);
    tasks.push_back(task);
    return nextId++;
};

const vector<Task>& TaskService::getAllTasks() const {
    return tasks;
};

Task* TaskService::getTaskById(int id){
    auto it = find_if(tasks.begin(), tasks.end(), [id](const Task& task){
        return task.getId() == id;
    });
    return it == tasks.end() ? nullptr: &(*it);
}

const Task* TaskService::getTaskById(int id) const {
    auto it = find_if(tasks.begin(), tasks.end(), [id](const Task& task){
        return task.getId() == id;
    });
    if (it != tasks.end()) {
        return &(*it);
    }
    return nullptr;
};

void TaskService::UpdateTask(
    int id,
    const string& title,
    const string& description,
    Priority priority,
    const string& dueDate
) {
    auto it = getTaskById(id);
    if (it) {
        it->setTitle(title);
        it->setDescription(description);
        it->setPriority(priority);
        it->setDueDate(dueDate);    
    }
    else {
        throw std::runtime_error("Task with ID " + std::to_string(id) + " not found.");
    }
};

void TaskService::completeTask(int id) {
    auto it = getTaskById(id);
    if (it) {
        it->MarkAsCompleted();
    }
    else {
        throw std::runtime_error("Task with ID " + std::to_string(id) + " not found.");
    }
};

void TaskService::markTaskPending(int id) {
    auto it = getTaskById(id);
    if (it) {
        it->MarkPending();
    }
    else {
        throw std::runtime_error("Task with ID " + std::to_string(id) + " not found.");
    }
};

void TaskService::deleteTask(int id) {
    auto it = std::find_if(
        tasks.begin(), tasks.end(),
        [id](const Task& task) { return task.getId() == id; }
    );
    if (it != tasks.end()) {
        tasks.erase(it);
    }
    else {
        throw std::runtime_error("Task with ID " + std::to_string(id) + " not found.");
    }
};

vector<Task> TaskService::searchTasks(const string& keyword) const {
    vector<Task> result;
    auto containsKeyword = [&keyword](const string& title) {
        return title.find(keyword) != string::npos;
    };
    for (const Task& task: tasks) {
        if (containsKeyword(task.getTitle())) {
            result.push_back(task);
        }
    };
    return result;
};

vector<Task> TaskService::getCompletedTasks() const {
    vector<Task> result;
    for (const Task& task : tasks) {
        if (task.isCompleted()) {
            result.push_back(task);
        }
    }
    return result;
};

vector<Task> TaskService::getPendingTasks() const {
    vector<Task> result;
    for (const Task& task : tasks) {
        if (!task.isCompleted()) {
            result.push_back(task);
        }
    }
    return result;
};