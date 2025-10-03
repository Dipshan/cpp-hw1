// File: student.h
// Description:
// Defines the Student struct and declares function prototypes for student data management

#ifndef STUDENT_H
#define STUDENT_H

#include <string> // defines the std::string class, which is used for handling text data
#include <vector> // defines the std::vector class, a dynamic array that can grow or shrink in size

// Represents a student record with personal details
struct Student {
    std::string id;
    std::string fName;
    std::string lName;
    std::string phone;
};

// Declares a global variable that holds all student records
// `extern` means the actual variable is defined in another file (student.cpp)
extern std::vector<Student> students;

// Loads student data from a file
// @param filename The path to the student data file
void loadStudents(const std::string &filename);

// Saves the current list of students to a file
// @param filename The path to the output student data file
void saveStudents(const std::string &filename);

// Checks if a student with a given ID exists in the system
// @param id The student ID to validate
// @return True if the student exists, false otherwise
bool isValidStudent(const std::string &id);

// Finds a student record by their ID
// @param id The student ID to find
// @return A constant pointer to the `Student` object, or `nullptr` if not found
const Student *findStudent(const std::string &id);

// Prints a formatted list of all students
void listStudents();

#endif