cmake_minimum_required(VERSION 3.16)

project(TodoApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(TodoApp
    main.cpp
    mainwindow.cpp
    task.cpp
    todolist.cpp
    category.cpp
    reminder.cpp
)

target_link_libraries(TodoApp PRIVATE Qt6::Widgets)