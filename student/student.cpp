// File: student.cpp
// Description:
// Implements functions for managing student data, including loading from a file, saving to a file, and searching for student records.

#include "student.h"
#include <fstream> // for file input and output operations
#include <iostream> // for standard input and output streams
#include <iomanip> // for input/output manipulators
#include <algorithm> // provides a collection of functions for operating on ranges of elements
#include <string> // defines the std::string class, which is used for handling text data
#include <sstream> // provides classes for performing formatted input and output on strings.

// Global vector to store all student records in memory
std::vector<Student> students;

// Loads student data from a file into the global `students` vector
// @param filename The name of the student data file (e.g., "student.dat")
void loadStudents(const std::string &filename) {
    std::ifstream fin(filename);
    if (!fin) {
        std::cerr << "Could not open file: " << filename << std::endl;
        return;
    }
    std::string header;
    std::getline(fin, header); // Skip header line

    std::string line;
    // Read each full line
    while (std::getline(fin, line)) {
        std::stringstream ss(line);
        Student s;
        // Use stringstream to parse the fields from the line
        if (ss >> s.fName >> s.lName >> s.id >> s.phone) {
            students.push_back(s);
        } else {
            std::cerr << "Error parsing line: " << line << std::endl;
        }
    }
    std::cout << "Loaded " << students.size() << " students." << std::endl;
    fin.close();
}


// Saves all student data from memory back to a file
// @param filename The name of the output file (e.g., "student.dat")
void saveStudents(const std::string &filename) {
    std::ofstream fout(filename);
    if (!fout) {
        std::cerr << "Could not save to file: " << filename << std::endl;
        return;
    }
    fout << "Firstname Lastname ID Phone\n"; // Write the header
    for (const auto &s: students) {
        fout << s.fName << ' ' << s.lName << ' ' << s.id << ' ' << s.phone << '\n';
    }
}

// Checks if a student with the given ID exists in the system
// @param id The student ID to check
// @return True if the student ID is found, false otherwise
bool isValidStudent(const std::string &id) {
    return std::any_of(students.begin(), students.end(),
                       [&](const Student &s) { return s.id == id; });
}

// Finds a student record by their ID
// @param id The student ID to search for
// @return A constant pointer to the found `Student` record, or `nullptr` if not found
const Student *findStudent(const std::string &id) {
    for (const auto &s: students) {
        if (s.id == id) {
            return &s;
        }
    }
    return nullptr;
}

// Displays a formatted list of all students to the console
void listStudents() {
    std::cout << std::string(60, '-') << std::endl;
    std::cout << std::left
            << std::setw(12) << "Firstname"
            << std::setw(12) << "Lastname"
            << std::setw(12) << "ID"
            << std::setw(16) << "Phone" << std::endl;
    std::cout << std::string(60, '-') << std::endl;
    for (const auto &s: students) {
        std::cout << std::setw(12) << s.fName
                << std::setw(12) << s.lName
                << std::setw(12) << s.id
                << std::setw(16) << s.phone << std::endl;
    }
}
