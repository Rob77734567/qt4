#include "todolist.h"

void TodoList::addTask(const Task &task)
{
    tasks.append(task);
}

void TodoList::editTask(int index, const Task &task)
{
    if (index >= 0 && index < tasks.size())
    {
        tasks[index] = task;
    }
}

void TodoList::removeTask(int index)
{
    if (index >= 0 && index < tasks.size())
    {
        tasks.removeAt(index);
    }
}

const QList<Task> &TodoList::getTasks() const
{
    return tasks;
}

int TodoList::getCompletedCount() const
{
    int count = 0;

    for (const Task &task : tasks)
    {
        if (task.isCompleted())
        {
            count++;
        }
    }

    return count;
}