#include "mainwindow.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QDate>
#include <QDateTime>

MainWindow::MainWindow()
{
    setWindowTitle("To-Do App");
    resize(900, 500);

    // =========================
    // Главный layout
    // =========================

    QHBoxLayout *mainLayout =
        new QHBoxLayout(this);

    // =========================
    // Левая часть
    // =========================

    QGroupBox *listGroup =
        new QGroupBox("Список задач");

    QVBoxLayout *listLayout =
        new QVBoxLayout(listGroup);

    taskList = new QListWidget();

    listLayout->addWidget(taskList);

    // =========================
    // Правая часть
    // =========================

    QGroupBox *editGroup =
        new QGroupBox("Редактирование задачи");

    QVBoxLayout *editLayout =
        new QVBoxLayout(editGroup);

    QFormLayout *formLayout =
        new QFormLayout();

    titleEdit = new QLineEdit();

    descriptionEdit = new QTextEdit();
    descriptionEdit->setMaximumHeight(100);

    categoryBox = new QComboBox();

    categoryBox->addItem("Учеба");
    categoryBox->addItem("Работа");
    categoryBox->addItem("Личные дела");
    categoryBox->addItem("Спорт");

    priorityBox = new QComboBox();

    priorityBox->addItem("Низкий");
    priorityBox->addItem("Средний");
    priorityBox->addItem("Высокий");

    deadlineEdit = new QDateEdit();

    deadlineEdit->setCalendarPopup(true);
    deadlineEdit->setDisplayFormat("dd.MM.yyyy");
    deadlineEdit->setDate(QDate::currentDate());

    reminderEdit = new QDateTimeEdit();

    reminderEdit->setCalendarPopup(true);

    reminderEdit->setDisplayFormat(
        "dd.MM.yyyy HH:mm"
    );

    reminderEdit->setDateTime(
        QDateTime::currentDateTime()
    );

    completedCheckBox =
        new QCheckBox("Выполнено");

    formLayout->addRow(
        "Название:",
        titleEdit
    );

    formLayout->addRow(
        "Описание:",
        descriptionEdit
    );

    formLayout->addRow(
        "Категория:",
        categoryBox
    );

    formLayout->addRow(
        "Приоритет:",
        priorityBox
    );

    formLayout->addRow(
        "Срок:",
        deadlineEdit
    );

    formLayout->addRow(
        "Напоминание:",
        reminderEdit
    );

    editLayout->addLayout(formLayout);

    editLayout->addWidget(
        completedCheckBox
    );

    // =========================
    // Кнопки
    // =========================

    QHBoxLayout *buttonLayout =
        new QHBoxLayout();

    addButton =
        new QPushButton("Добавить");

    saveButton =
        new QPushButton("Сохранить");

    deleteButton =
        new QPushButton("Удалить");

    clearButton =
        new QPushButton("Очистить");

    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(saveButton);
    buttonLayout->addWidget(deleteButton);
    buttonLayout->addWidget(clearButton);

    editLayout->addStretch();
    editLayout->addLayout(buttonLayout);

    mainLayout->addWidget(listGroup, 1);
    mainLayout->addWidget(editGroup, 2);

    // =========================
    // Связывание GUI и логики
    // =========================

    connect(
        addButton,
        &QPushButton::clicked,
        this,
        &MainWindow::addTask
    );

    connect(
        saveButton,
        &QPushButton::clicked,
        this,
        &MainWindow::saveTask
    );

    connect(
        deleteButton,
        &QPushButton::clicked,
        this,
        &MainWindow::deleteTask
    );

    connect(
        clearButton,
        &QPushButton::clicked,
        this,
        &MainWindow::clearForm
    );

    connect(
        taskList,
        &QListWidget::currentRowChanged,
        this,
        &MainWindow::loadTask
    );
}
    Task MainWindow::createTaskFromForm()
{
    Task task;

    task.setTitle(
        titleEdit->text()
    );

    task.setDescription(
        descriptionEdit->toPlainText()
    );

    Category category(
        categoryBox->currentText()
    );

    task.setCategory(category);

    task.setPriority(
        priorityBox->currentIndex() + 1
    );

    task.setDeadline(
        deadlineEdit->date()
    );

    Reminder reminder;

    reminder.setRemindAt(
        reminderEdit->dateTime()
    );

    reminder.enable();

    task.setReminder(reminder);

    if (completedCheckBox->isChecked())
    {
        task.markCompleted();
    }
    else
    {
        task.markUncompleted();
    }

    return task;
}
void MainWindow::addTask()
{
    Task task =
        createTaskFromForm();

    todoList.addTask(task);

    refreshTaskList();

    clearForm();
}
void MainWindow::saveTask()
{
    int index =
        taskList->currentRow();

    if (index < 0)
    {
        return;
    }

    Task task =
        createTaskFromForm();

    todoList.editTask(
        index,
        task
    );

    refreshTaskList();

    taskList->setCurrentRow(index);
}
void MainWindow::deleteTask()
{
    int index =
        taskList->currentRow();

    if (index < 0)
    {
        return;
    }

    todoList.removeTask(index);

    refreshTaskList();

    clearForm();
}
void MainWindow::clearForm()
{
    taskList->setCurrentRow(-1);

    titleEdit->clear();

    descriptionEdit->clear();

    categoryBox->setCurrentIndex(0);

    priorityBox->setCurrentIndex(0);

    deadlineEdit->setDate(
        QDate::currentDate()
    );

    reminderEdit->setDateTime(
        QDateTime::currentDateTime()
    );

    completedCheckBox->setChecked(false);
}
void MainWindow::loadTask(int index)
{
    if (index < 0 ||
        index >= todoList.getTasks().size())
    {
        return;
    }

    const Task &task =
        todoList.getTasks()[index];

    titleEdit->setText(
        task.getTitle()
    );

    descriptionEdit->setPlainText(
        task.getDescription()
    );

    categoryBox->setCurrentText(
        task.getCategory().getName()
    );

    priorityBox->setCurrentIndex(
        task.getPriority() - 1
    );

    deadlineEdit->setDate(
        task.getDeadline()
    );

    reminderEdit->setDateTime(
        task.getReminder().getRemindAt()
    );

    completedCheckBox->setChecked(
        task.isCompleted()
    );
}
void MainWindow::refreshTaskList()
{
    taskList->clear();

    const QList<Task> &tasks =
        todoList.getTasks();

    for (const Task &task : tasks)
    {
        QString text;

        if (task.isCompleted())
        {
            text = "[X] ";
        }
        else
        {
            text = "[ ] ";
        }

        text += task.getTitle();

        taskList->addItem(text);
    }
}
