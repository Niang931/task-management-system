#include "models/Task.hpp"

#include <stdexcept>
#include <utility>


Task::Task(int id, string title, string description, Priority priority, string dueDate)
    : id(id), title(std::move(title)), description(std::move(description)), completed(false), priority(priority), dueDate(std::move(dueDate))
     {
        if (this->title.empty()){
            throw std::invalid_argument("Title cannot be empty");
        }
}

int Task::getId() const noexcept {
    return id;
}

const string Task::getTitle() const noexcept {
    return title;
}

const string Task::getDescription() const noexcept {
    return description;
}

bool Task::isCompleted() const noexcept {
    return completed;
}

Priority Task::getPriority() const noexcept {
    return priority;
}

const string Task::getDueDate() const noexcept {
    return dueDate;
}

void Task::setTitle(const string& Newtitle) {
    if (Newtitle.empty()) {
        throw std::invalid_argument("Title cannot be empty");
    }
    title = Newtitle;
}

void Task::setDescription(const string& Newdescription) {
    description = Newdescription;
}

void Task::setCompleted(bool Newcompleted) {
    completed = Newcompleted;
}

void Task::setPriority(Priority Newpriority) {
    priority = Newpriority;
}

void Task::setDueDate(const string& NewdueDate) {
    dueDate = NewdueDate;
}

void Task::MarkAsCompleted() {
    completed = true;
}

void Task::MarkPending() {
    completed = false;
}