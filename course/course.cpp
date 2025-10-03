// File: course.cpp
// Description:
// Implements functions for managing course data, including loading from a file, saving to a file, and searching for course records.

#include "course.h"
#include <fstream> // for file input and output operations
#include <iostream> // for standard input and output streams
#include <iomanip> // for input/output manipulators
#include <algorithm> // provides a collection of functions for operating on ranges of elements

// Global vector to store all course records.
std::vector<Course> courses;

// Loads course data from a file into the global `courses` vector
// @param filename The name of the course data file (e.g., "course.dat")
void loadCourses(const std::string &filename) {
    std::ifstream fin(filename);
    if (!fin) {
        std::cerr << "Could not open file: " << filename << std::endl;
        return;
    }
    std::string header;
    std::getline(fin, header); // Skip the header line
    Course c;
    while (fin >> c.courseNumber >> c.courseName) {
        courses.push_back(c); // Add each record to the vector
    }
    std::cout << "Loaded " << courses.size() << " courses." << std::endl;
}

// Saves all course data from memory back to a file
// @param filename The name of the output file (e.g., "course.dat")
void saveCourses(const std::string &filename) {
    std::ofstream fout(filename);
    if (!fout) {
        std::cerr << "Could not save to file: " << filename << std::endl;
        return;
    }
    fout << "CourseNumber CourseName\n"; // Write the header
    for (const auto &c: courses) {
        fout << c.courseNumber << ' ' << c.courseName << '\n';
    }
}

// Checks if a course with the given course number exists
// @param courseNumber The course number to check
// @return true if the course number is found, false otherwise
bool isValidCourse(const std::string &courseNumber) {
    return std::any_of(courses.begin(), courses.end(),
                       [&](const Course &c) { return c.courseNumber == courseNumber; });
}

// Finds a course record by its course number
// @param courseNumber The course number to search for
// @return A constant pointer to the found `Course` record, or `nullptr` if not found
const Course *findCourse(const std::string &courseNumber) {
    for (const auto &c: courses) {
        if (c.courseNumber == courseNumber) {
            return &c;
        }
    }
    return nullptr;
}

// Displays a formatted list of all courses to the console
void listCourses() {
    std::cout << std::string(40, '-') << std::endl;
    std::cout << std::left
            << std::setw(15) << "CourseNumber"
            << std::setw(25) << "CourseName" << std::endl;
    std::cout << std::string(40, '-') << std::endl;
    for (const auto &c: courses) {
        std::cout << std::setw(15) << c.courseNumber
                << std::setw(25) << c.courseName << std::endl;
    }
}
