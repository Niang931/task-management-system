#include "ui/MainWindow.hpp"

#include <QListWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent): QMainWindow(parent) {
    setupUI();

};

void MainWindow::setupUI() {
    setWindowTitle("Task Manager");
    resize(800, 550);

    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);

    //Application title
    QLabel* title = new QLabel("My Tasks", centralWidget);

    //Search input
    searchInput = new QLineEdit(centralWidget);
    searchInput->setPlaceholderText("Search tasks...");

    //Filter
    filterBox = new QComboBox(centralWidget);
    filterBox->addItems( {
        "All", "Pending", "Completed"
    });

    //Task list
    taskList = new QListWidget(centralWidget);
    
    //Buttons
    QPushButton* addButton = new QPushButton("Add Task", centralWidget);
    QPushButton* completeButton = new QPushButton("Complete Task", centralWidget);
    QPushButton* deleteButton = new QPushButton("Delete Task", centralWidget);

    //Layout for search and filter
    QHBoxLayout* filterLayout = new QHBoxLayout();

    filterLayout->addWidget(searchInput);
    filterLayout->addWidget(filterBox);

    //Layout for buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(completeButton);
    buttonLayout->addWidget(deleteButton);

    //Main Layout
    mainLayout->addWidget(title);
    mainLayout->addLayout(filterLayout);
    mainLayout->addWidget(taskList);
    mainLayout->addLayout(buttonLayout);

    setCentralWidget(centralWidget);

    //Event connections
    connect(addButton, &QPushButton::clicked, this, &MainWindow::addTask);
    connect(completeButton, &QPushButton::clicked, this, &MainWindow::completeTask);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteTask);
    connect(searchInput, &QLineEdit::textChanged, this, &MainWindow::refreshTaskList);
    connect(filterBox, &QComboBox::currentTextChanged, this, &MainWindow::refreshTaskList);

    refreshTaskList();
}

//Refresh display tasks
void MainWindow::refreshTaskList() {
    taskList->clear();

    const auto& tasks = taskService.getAllTasks();

    QString keyword = searchInput->text();

    int filterIndex = filterBox->currentIndex();

    for (const Task& task : tasks) {
        QString taskTitle = QString::fromStdString(task.getTitle());

        if (!taskTitle.contains(keyword, Qt::CaseInsensitive)){
            continue;
        }

        if (filterIndex == 1 && task.isCompleted()) {
            continue;
        }

        if (filterIndex == 2 && !task.isCompleted()) {
            continue;
        }

        QString status = task.isCompleted() ? "[Completed]" : "[Pending]";
        QListWidgetItem* item = new QListWidgetItem(status + " " + QString::number(task.getId()));

        item->setData(Qt::UserRole, task.getId());
        item->setData(Qt::DisplayRole, task.getTitle().c_str() + status);

        taskList->addItem(item);
    }
}

void MainWindow::addTask() {
    bool accepted = false;
    QString title = QInputDialog::getText(
        this,
        "Add Task",
        "Task title: ",
        QLineEdit::Normal,
        "", 
        &accepted
    );
    if (!accepted || title.trimmed().isEmpty()) {
        return;
    }

    try {
        taskService.createTask(title.trimmed().toStdString(), "", Priority::Medium);
        refreshTaskList();
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "Error", e.what());
    }
}

void MainWindow::completeTask() {
    QListWidgetItem* selectedItem = taskList->currentItem();
    if (!selectedItem) {
        QMessageBox::warning(this, "Error", "Please select a task to complete.");
        return;
    }

    // QListWidgetItem* item = taskList->currentItem();
    int taskId = selectedItem->data(Qt::UserRole).toInt();
    try{
        taskService.completeTask(taskId);
        refreshTaskList();
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "Error", e.what());
    }
}

void MainWindow::deleteTask() {
    QListWidgetItem* item = taskList->currentItem();
    if (!item) {
        QMessageBox::warning(this, "Error", "Please select a task to delete.");
        return;}

    int taskId = item->data(Qt::UserRole).toInt();
    taskService.deleteTask(taskId);
    refreshTaskList();
}