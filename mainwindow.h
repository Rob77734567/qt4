#pragma once

#include <QWidget>

#include <QListWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QDateTimeEdit>
#include <QCheckBox>
#include <QPushButton>

#include "todolist.h"

class MainWindow : public QWidget
{
private:
    TodoList todoList;

    QListWidget *taskList;

    QLineEdit *titleEdit;
    QTextEdit *descriptionEdit;

    QComboBox *categoryBox;
    QComboBox *priorityBox;

    QDateEdit *deadlineEdit;
    QDateTimeEdit *reminderEdit;

    QCheckBox *completedCheckBox;

    QPushButton *addButton;
    QPushButton *saveButton;
    QPushButton *deleteButton;
    QPushButton *clearButton;

    void addTask();
    void saveTask();
    void deleteTask();
    void clearForm();

    void loadTask(int index);
    void refreshTaskList();

    Task createTaskFromForm();

public:
    MainWindow();
};