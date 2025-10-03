// File: course.h
// Description:
// Defines the Course struct and declares function prototypes for course data management.

#ifndef COURSE_H
#define COURSE_H

#include <string> // defines the std::string class, which is used for handling text data
#include <vector> // defines the std::vector class, a dynamic array that can grow or shrink in size

// Represents a course record
struct Course {
    std::string courseNumber;
    std::string courseName;
};

// Declares a global vector to store all course records
// `extern` means the actual variable is defined in another file (course.cpp)
extern std::vector<Course> courses;

// Loads course data from a file
// @param filename The path to the course data file
void loadCourses(const std::string &filename);

// Saves the current list of courses to a file
// @param filename The path to the output course data file
void saveCourses(const std::string &filename);

// Checks if a course with a given course number exists
// @param courseNumber The course number to validate
// @return true if the course exists, false otherwise
bool isValidCourse(const std::string &courseNumber);

// Finds a course record by its course number
// @param courseNumber The course number to find
// @return A constant pointer to the `Course` object, or `nullptr` if not found
const Course *findCourse(const std::string &courseNumber);

// Prints a formatted list of all courses
void listCourses();

#endif