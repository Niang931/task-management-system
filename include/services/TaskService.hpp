#ifndef TASK_SERVICE_HPP
#define TASK_SERVICE_HPP

#include "models/Task.hpp"
#include <vector>
#include <string>
#include <optional>
using namespace std;

class TaskService {
private:
    vector<Task> tasks;
    int nextId = 1;
public:
    //Create
    int createTask(
        const string& title,
        const string& description,
        Priority priority,
        const string& dueDate = ""
    );
    //Read
    const vector<Task>& getAllTasks() const;
    const Task* getTaskById(int id) const;

    //helper
    Task* getTaskById(int id);

    //Update
    void UpdateTask(
        int id,
        const string& title,
        const string& description,
        Priority priority,
        const string& dueDate = ""
    );
    void completeTask(int id);
    void markTaskPending(int id);

    //Delete
    void deleteTask(int id);

    //Search and filter
    vector<Task> searchTasks(
        const string& keyword
    ) const;

    vector<Task> getCompletedTasks() const;
    vector<Task> getPendingTasks() const;

};


#endif // TASK_SERVICE_HPP