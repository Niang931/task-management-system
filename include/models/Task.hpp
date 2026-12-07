#ifndef TASK_HPP
#define TASK_HPP
#include <string>
using namespace std;

enum class Priority {
    Low,
    Medium,
    High
};

class Task {
private:
    int id;
    string title;
    string description;
    bool completed;
    Priority priority;
    string dueDate;

public:
    Task(int id, const string title, const string description, Priority priority, string dueDate = "");

    // Getters
    int getId() const noexcept;
    const string getTitle() const noexcept;
    const string getDescription() const noexcept;
    bool isCompleted() const noexcept;
    Priority getPriority() const noexcept;
    const string getDueDate() const noexcept;

    //Operations
    void setTitle(const string& title);
    void setDescription(const string& description);
    void setCompleted(bool completed);
    void setPriority(Priority priority);
    void setDueDate(const string& dueDate);

    void MarkAsCompleted();
    void MarkPending();
};


#endif
