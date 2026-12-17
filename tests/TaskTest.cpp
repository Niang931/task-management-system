#include <gtest/gtest.h>
#include "models/Task.hpp"
#include <stdexcept>


TEST(TaskTest, NewTaskStartsAsPending) {
    Task task(1, "Test Task", "This is a test task.", Priority::Medium);
    EXPECT_FALSE(task.isCompleted());
}

TEST(TaskTest, NewTaskHasCorrectTitle){
    Task task(1, "Test Task", "This is a test task.", Priority::Medium);
    EXPECT_EQ(task.getTitle(), "Test Task");
}

TEST(TaskTest, NewTaskHasCorrectPriority){
    Task task(1, "Test Task", "This is a test task.", Priority::Medium);
    EXPECT_EQ(task.getPriority(), Priority::Medium);
}

TEST(TaskTest, EmptyTitleThrowsException) {
    EXPECT_THROW(Task task(1, "", "This is a test task.", Priority::Medium), std::invalid_argument);
}

TEST(TaskTest, MarkCompletedChangeStatus){
    Task task(1, "Test Task", "This is a test task.", Priority::Medium);
    task.MarkAsCompleted();
    EXPECT_TRUE(task.isCompleted());
}

TEST(TaskTest, MarkPendingChangeStatus){
    Task task(1, "Test Task", "This is a test task.", Priority::Medium);
    task.MarkAsCompleted();
    task.MarkPending();
    EXPECT_FALSE(task.isCompleted());
}

TEST(TaskTest, SetTitleUpdatesTitle) {
    Task task(1, "Old Title", "This is a test task.", Priority::Medium);
    task.setTitle("New Title");
    EXPECT_EQ(task.getTitle(), "New Title");
}

TEST(TaskTest, SetPriotiyUpdatesPriority) {
    Task task(1, "Test Task", "This is a test task.", Priority::Medium);
    task.setPriority(Priority::High);
    EXPECT_EQ(task.getPriority(), Priority::High);
}