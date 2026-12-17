#include <gtest/gtest.h>
#include "services/TaskService.hpp"
#include <stdexcept>


class TaskServiceTest : public :: testing::Test {
protected:
    TaskService service;

    // void SetUp() override {
    //     // Prepare initial test data
    // }

    // void TearDown() override {
    //     // Clean up after each test
    // }
};


TEST_F(TaskServiceTest, CreateTaskReturnsUniqueId){
    int taskId1 = service.createTask("Task 1", "Description 1", Priority::Medium);
    int taskId2 = service.createTask("Task 2", "Description 2", Priority::High);
    EXPECT_NE(taskId1, taskId2);
}

TEST_F(TaskServiceTest, CreateTaskStoresTask) {
    int taskId = service.createTask("Task 1", "Description 1", Priority::Medium);
    const Task* task = service.getTaskById(taskId);
    ASSERT_NE(task, nullptr);
}

TEST_F(TaskServiceTest, GetAllTasksReturnsAllTasks){
    int taskId1 = service.createTask("Task 1", "Description 1", Priority::Medium);
    int taskId2 = service.createTask("Task 2", "Description 2", Priority::High);
    int taskId3 = service.createTask("Task 3", "Description 3", Priority::Low);
    ASSERT_EQ(service.getAllTasks().size(), 3);
}

TEST_F(TaskServiceTest, GetTaskByIdReturnsCorrectTask) {
    int taskId = service.createTask("Task 1", "Description 1", Priority::Medium);
    const Task* task = service.getTaskById(taskId);
    ASSERT_NE(task, nullptr);
    EXPECT_EQ(task->getTitle(), "Task 1");
    EXPECT_EQ(task->getDescription(), "Description 1");
    EXPECT_EQ(task->getPriority(), Priority::Medium);
}

TEST_F(TaskServiceTest, GetTaskByInvalidIdReturnsNullptr){
    const Task* task = service.getTaskById(999);
    EXPECT_EQ(task, nullptr);
}

TEST_F(TaskServiceTest, UpdateTaskChangesTaskDetails){
    int taskId = service.createTask("Task 1", "Description 1", Priority::Medium);
    service.UpdateTask(taskId, "Update title",
    "Update description", Priority::High);
    const Task* task = service.getTaskById(taskId);
    ASSERT_NE(task, nullptr);
    EXPECT_EQ(task->getTitle(), "Update title");
    EXPECT_EQ(task->getDescription(), "Update description");
    EXPECT_EQ(task->getPriority(), Priority::High);
}

TEST_F(TaskServiceTest, DeleteTaskRemovesTask){
    int taskId = service.createTask("Task 1", "Description 1", Priority::Medium);
    service.deleteTask(taskId);
    const Task* task = service.getTaskById(taskId);
    EXPECT_EQ(task, nullptr);
}

TEST_F(TaskServiceTest, UpdateNonexistentTaskThrowsException){
    EXPECT_THROW(service.UpdateTask(999, "Title", "Description", Priority::Low), std::runtime_error);
}

TEST_F(TaskServiceTest, CompleteNonexistentTaskThrowsException){
    EXPECT_THROW(service.completeTask(999), std::runtime_error);    
}

TEST_F(TaskServiceTest, DeleteNonexistentTaskThrowsException){
    EXPECT_THROW(service.deleteTask(999), std::runtime_error);
}

TEST_F(TaskServiceTest, UpdateTaskAtomicity){
    int taskId = service.createTask("Task 1", "Description 1", Priority::Medium);
    EXPECT_THROW(service.UpdateTask(999, "Update title", "Update description", Priority::High), std::runtime_error);
    const Task* task = service.getTaskById(taskId);
    ASSERT_NE(task, nullptr);
    EXPECT_EQ(task->getTitle(), "Task 1");
    EXPECT_EQ(task->getDescription(), "Description 1");
    EXPECT_EQ(task->getPriority(), Priority::Medium);
}

TEST_F(TaskServiceTest, GetCompletedTasksReturnsOnlyCompleted){
    int taskId1 = service.createTask("Task 1", "Description 1", Priority::Medium);
    int taskId2 = service.createTask("Task 2", "Description 2", Priority::High);
    int taskId3 = service.createTask("Task 3", "Description 3", Priority::Low);
    service.completeTask(taskId1);
    EXPECT_EQ(service.getCompletedTasks().size(), 1);
    EXPECT_EQ(service.getCompletedTasks()[0].getId(), taskId1);
}

TEST_F(TaskServiceTest, GetPendingTasksReturnsOnlyPending){
    int taskId1 = service.createTask("Task 1", "Description 1", Priority::Medium);
    int taskId2 = service.createTask("Task 2", "Description 2", Priority::High);
    int taskId3 = service.createTask("Task 3", "Description 3", Priority::Low);
    service.completeTask(taskId1);
    EXPECT_EQ(service.getPendingTasks().size(), 2);
    EXPECT_EQ(service.getPendingTasks()[0].getId(), taskId2);
    EXPECT_EQ(service.getPendingTasks()[1].getId(), taskId3);
}

TEST_F(TaskServiceTest, SearchTasksReturnsMatchingTasks){
    int taskId1 = service.createTask("Task 1", "Description 1", Priority::Medium);
    int taskId2 = service.createTask("Task 2", "Description 2", Priority::High);
    int taskId3 = service.createTask("Another Task", "Description 3", Priority::Low);
    EXPECT_EQ(service.searchTasks("Task").size(), 3);
}

TEST_F(TaskServiceTest, SearchTasksReturnsEmptyForNoMatches){
    int taskId1 = service.createTask("Task 1", "Description 1", Priority::Medium);
    int taskId2 = service.createTask("Task 2", "Description 2", Priority::High);
    int taskId3 = service.createTask("Another Task", "Description 3", Priority::Low);
    EXPECT_EQ(service.searchTasks("Nonexistent").size(), 0);
}