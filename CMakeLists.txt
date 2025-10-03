cmake_minimum_required(VERSION 4.0)
project(HW1)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(HW1
        main.cpp
        student/student.cpp
        course/course.cpp
        grade/grade.cpp
)
