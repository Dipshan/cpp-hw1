#  CS501 HW1

### Author: Deepshan Adhikari
### Email: deepadh@siue.edu
### Student ID: 800846035

---

### Project Description
- This is a menu-driven program in C++ that helps manage information for a university's students, courses, and grades.  
- The program reads data from three files (`student.dat`, `course.dat`, and `grade.dat`) at startup and stores it in memory.  
- It provides a menu of options for the user to perform various management and reporting tasks.  
- When the user chooses to exit, all changes are saved back to the respective data files, ensuring data persistence.

---

### **Features**
The program provides the following functionalities through a menu:

1.  **Add/modify a Grade**: Allows a user to add a new grade or change an existing one for a specific student and course. The program validates that both the student ID and course number exist and that the entered grade is one of A, B, C, D, F, or I.
2.  **Remove a Grade**: Removes a specific grade entry based on the student ID and course number.
3.  **Student Grade Report**: Generates a detailed grade report for a single student or for all students. The report is displayed in a clear, formatted table with the following fields: Firstname, Lastname, ID, CourseName, CourseNumber, and Grade.
4.  **Course Grade Report**: Generates a report showing all grades for a single course or for all courses. The output format is consistent with the student report.
5.  **List Students**: Displays a list of all students in a table format, including their Firstname, Lastname, ID, and Phone number.
6.  **Display Course Listing**: Displays a list of all courses in a table format, including their CourseNumber and CourseName.
7.  **Exit**: Saves all updated student, course, and grade data back to the corresponding `.dat` files and terminates the program.

---

### **Data Structures**
The program uses a `std::vector` for each type of data (`Student`, `Course`, and `Grade`) to store records in memory.  
This choice is efficient for the given problem size (up to 10,000 students and 1,000 courses).  
The data is structured using `structs` that represent a single record for a student, course, or grade.

* `std::vector<Student>`: Stores all student records.
* `std::vector<Course>`: Stores all course records.
* `std::vector<Grade>`: Stores all grade records, which link students to courses via their IDs.

---

### **How to Compile and Run**
This program is designed to be compiled and run using **CLion IDE**. But can also be use in **VSCode**

1.  Open the project in CLion or VSCode.
2.  Ensure the `.dat` files (`student.dat`, `course.dat`, `grade.dat`) are located in the correct relative paths for the program to find them (e.g., in the `student`, `course`, and `grade` directories respectively, relative to the executable).
3.  Click on green play button on top of main.cpp file to run the code
4.  Click on red stop button to terminate the process.