// File: main.cpp
// Description:
// - Entry point of the application.
// - Implements the menu-driven interface that allows the user to manage students, courses, and grades.
// - Data is loaded from files at startup, and saved back before exit.

#include "student/student.h"
#include "course/course.h"
#include "grade/grade.h"
#include <fstream> // for file input and output operations
#include <iostream> // for standard input and output streams

int main() {
    // Load initial data from files
    // Each function loads the records from respective '.dat' files
    loadStudents("student/student.txt");
    loadCourses("course/course.dat");
    loadGrades("grade/grade.dat");

    int choice = 0;
    do {
        // Display menu options to the user
        std::cout << "1. Add/modify a grade" << std::endl;
        std::cout << "2. Remove a grade" << std::endl;
        std::cout << "3. Student grade report" << std::endl;
        std::cout << "4. Course grade report" << std::endl;
        std::cout << "5. List students" << std::endl;
        std::cout << "6. Display course listing" << std::endl;
        std::cout << "7. Exit" << std::endl;
        std::cout << "Enter choice: ";

        // Validate if user enters non-numeric input
        if (!(std::cin >> choice)) {
            // If input is not an integer
            std::cout << "Invalid input. Please enter a number from 1 to 7." << std::endl;
            std::cin.clear(); // Clear the error flags
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard invalid input
            choice = 0; // Set choice to a value that keeps the loop running
            continue; // Skip the switch and start the loop again
        }

        // Handle user selection
        switch (choice) {
            case 1:
                // Adds a new grade or updates an existing one
                addOrModifyGrade();
                break;
            case 2:
                // Deletes a specific grade entry
                removeGrade();
                break;
            case 3:
                // Generates and displays a grade report for a student
                studentReport();
                break;
            case 4:
                // Generates and displays a grade report for a course
                courseReport();
                break;
            case 5:
                // Displays list of all students
                listStudents();
                break;
            case 6:
                // Displays list of all courses
                listCourses();
                break;
            case 7:
                // Save data before exiting
                saveStudents("student/student.dat");
                saveCourses("course/course.dat");
                saveGrades("grade/grade.dat");
                std::cout << "Data saved. Exiting..." << std::endl;
                break;
            default:
                // Handle invalid menu option
                std::cout << "Invalid input. Please enter a number from 1 to 7." << std::endl;
                break;
        }
    } while (choice != 7); // Loop continues until the user selects '7' to exit

    return 0;
}
