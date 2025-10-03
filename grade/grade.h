// File: grade.h
// Description:
// Defines the Grade struct and declares function prototypes for grade data management and reporting.

#ifndef GRADE_H
#define GRADE_H

#include <string> // defines the std::string class, which is used for handling text data
#include <vector> // defines the std::vector class, a dynamic array that can grow or shrink in size

// Represents a grade record, linking a student to a course
struct Grade {
    std::string studentId;
    std::string courseNumber;
    std::string grade; // Valid grades: "A", "B", "C", "D", "F", "I"
};

// Declares a global vector to store all grade records
// `extern` means the actual variable is defined in another file (grade.cpp)
extern std::vector<Grade> grades;

// Loads grade data from a file
// @param filename The path to the grade data file
void loadGrades(const std::string &filename);

// Saves the current list of grades to a file
// @param filename The path to the output grade data file
void saveGrades(const std::string &filename);

// Prompts the user to add or modify a grade record
void addOrModifyGrade();

// Prompts the user to remove a grade record
void removeGrade();

// Generates and displays a grade report for students
void studentReport();

// Generates and displays a grade report for courses
void courseReport();

#endif