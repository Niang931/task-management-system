#ifndef MAIN_WINDOW_HPP
#define MAIN_WINDOW_HPP

#include "services/TaskService.hpp"
#include <QMainWindow>

class QListWidget;
class QLineEdit;
class QComboBox;

class MainWindow : public QMainWindow {
private:
    TaskService taskService;

    QListWidget* taskList;
    QLineEdit* searchInput;
    QComboBox* filterBox;

    void setupUI();
    void refreshTaskList();

    void addTask();
    void completeTask();
    void deleteTask();


public:
    explicit MainWindow(QWidget* parent = nullptr);
};

#endif // MAIN_WINDOW_HPP