// File: grade.cpp
// Description:
// Implements functions for managing grade data, including loading from a file, saving to a file, and performing grade-related operations and reports.

#include "grade.h"
#include "../student/student.h"
#include "../course/course.h"
#include <fstream> // for file input and output operations
#include <iostream> // for standard input and output streams
#include <iomanip> // for input/output manipulators
#include <algorithm> // provides a collection of functions for operating on ranges of elements
#include <cctype> // for checking the type of a character (e.g., digit, letter)

// Global vector to store all grade records
std::vector<Grade> grades;

// Converts a string to all uppercase characters
// @param s The string to convert
// @return The uppercase version of the string
static std::string toUpper(std::string s) {
    for (auto &ch: s) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    return s;
}

// Checks if a given string represents a valid letter grade
// @param g The grade string to validate
// @return True if the grade is valid (A, B, C, D, F, or I), false otherwise
static bool isValidLetterGrade(const std::string &g) {
    auto G = toUpper(g);
    return (G == "A" || G == "B" || G == "C" || G == "D" || G == "F" || G == "I");
}

// Loads grade data from a file into the global `grades` vector
// @param filename The name of the grade data file (e.g., "grade.dat")
void loadGrades(const std::string &filename) {
    std::ifstream fin(filename);
    if (!fin) {
        std::cerr << "Could not open file: " << filename << std::endl;
        return;
    }
    std::string header;
    std::getline(fin, header); // Skip the header line
    Grade gr;
    while (fin >> gr.studentId >> gr.courseNumber >> gr.grade) {
        grades.push_back(gr); // Add each record to the vector
    }
    std::cout << "Loaded " << grades.size() << " grades." << std::endl;
}

// Saves all grade data from memory back to a file
// @param filename The name of the output file (e.g., "grade.dat")
void saveGrades(const std::string &filename) {
    std::ofstream fout(filename);
    if (!fout) {
        std::cerr << "Could not save to file: " << filename << std::endl;
        return;
    }
    fout << "StudentID CourseNumber Grade\n"; // write the header
    for (const auto &g: grades) {
        fout << g.studentId << ' ' << g.courseNumber << ' ' << toUpper(g.grade) << '\n';
    }
}

// Handles adding or modifying a grade based on user input
// It validates student ID, course number, and the grade itself
void addOrModifyGrade() {
    std::string sid, cno, grd;
    std::cout << "Enter Student ID (or Q to quit): ";
    std::cin >> sid;
    if (toUpper(sid) == "Q") return;

    if (!isValidStudent(sid)) {
        std::cout << "Student ID does not exist." << std::endl;
        return;
    }

    std::cout << "Enter Course Number: ";
    std::cin >> cno;
    if (!isValidCourse(cno)) {
        std::cout << "Course number does not exist." << std::endl;
        return;
    }

    std::cout << "Enter Grade (A/B/C/D/F/I) or Q to quit: ";
    std::cin >> grd;
    if (toUpper(grd) == "Q") return;

    if (!isValidLetterGrade(grd)) {
        std::cout << "Invalid grade. Must be one of A, B, C, D, F, I (or Q to quit)." << std::endl;
        return;
    }
    grd = toUpper(grd);

    // Check if the grade already exists for the student and course
    for (auto &g: grades) {
        if (g.studentId == sid && g.courseNumber == cno) {
            g.grade = grd; // Modify the existing grade
            std::cout << "Grade updated." << std::endl;
            return;
        }
    }
    // If not found, add a new grade entry.
    grades.push_back({sid, cno, grd});
    std::cout << "Grade added." << std::endl;
}

// Removes a grade from the system based on user-provided student ID and course number
void removeGrade() {
    std::string sid, cno;
    std::cout << "Enter Student ID: ";
    std::cin >> sid;
    std::cout << "Enter Course Number: ";
    std::cin >> cno;

    // `std::remove_if` and `std::vector::erase` for efficient removal
    auto oldSize = grades.size();
    grades.erase(std::remove_if(grades.begin(), grades.end(),
                                [&](const Grade &g) { return g.studentId == sid && g.courseNumber == cno; }),
                 grades.end());
    if (grades.size() == oldSize) {
        std::cout << "No such grade found." << std::endl;
    } else {
        std::cout << "Grade removed." << std::endl;
    }
}

// Generates and displays a grade report for a specific student or all students
void studentReport() {
    std::string sid;
    std::cout << "Enter Student ID (* for all): ";
    std::cin >> sid;

    if (sid != "*" && !isValidStudent(sid)) {
        std::cout << "Student ID not found" << std::endl;
        return;
    }

    // Print the header for the report table.
    std::cout << std::string(80, '-') << std::endl;
    std::cout << std::left
            << std::setw(12) << "Firstname"
            << std::setw(12) << "Lastname"
            << std::setw(10) << "ID"
            << std::setw(20) << "CourseName"
            << std::setw(15) << "CourseNumber"
            << std::setw(6) << "Grade" << std::endl;
    std::cout << std::string(80, '-') << std::endl;

    // Iterate through all grades and print a record if it matches the criteria
    for (const auto &g: grades) {
        if (sid == "*" || g.studentId == sid) {
            const Student *s = findStudent(g.studentId);
            const Course *c = findCourse(g.courseNumber);
            if (!s || !c) continue; // skip if student or course is not found
            std::cout << std::setw(12) << s->fName
                    << std::setw(12) << s->lName
                    << std::setw(10) << s->id
                    << std::setw(20) << c->courseName
                    << std::setw(15) << c->courseNumber
                    << std::setw(6) << toUpper(g.grade) << std::endl;
        }
    }
}

// Generates and displays a grade report for a specific course or all courses
void courseReport() {
    std::string cno;
    std::cout << "Enter Course Number (* for all): ";
    std::cin >> cno;

    if (cno != "*" && !isValidCourse(cno)) {
        std::cout << "Course number not found." << std::endl;
        return;
    }

    // Print the header for the report table
    std::cout << std::string(80, '-') << std::endl;
    std::cout << std::left
            << std::setw(12) << "Firstname"
            << std::setw(12) << "Lastname"
            << std::setw(10) << "ID"
            << std::setw(20) << "CourseName"
            << std::setw(15) << "CourseNumber"
            << std::setw(6) << "Grade" << std::endl;
    std::cout << std::string(80, '-') << std::endl;

    // Iterate through all grades and print a record if it matches the criteria
    for (const auto &g: grades) {
        if (cno == "*" || g.courseNumber == cno) {
            const Student *s = findStudent(g.studentId);
            const Course *c = findCourse(g.courseNumber);
            if (!s || !c) continue; // skip if student or course is not found
            std::cout << std::setw(12) << s->fName
                    << std::setw(12) << s->lName
                    << std::setw(10) << s->id
                    << std::setw(20) << c->courseName
                    << std::setw(15) << c->courseNumber
                    << std::setw(6) << toUpper(g.grade) << std::endl;
        }
    }
}
