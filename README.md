# University Student Management System

A console-based C++ application for managing university student records.
The project applies data structures and algorithms such as a custom hash
table, separate chaining, searching, merge sort, and quick sort.

## Features

- Add a new student
- Search for a student by ID
- Update student information
- Delete a student
- Display all students
- Sort students by GPA
- Sort students by name
- Filter students by major
- Calculate average GPA

## Student Information

Each student record contains:

- Student ID
- Full name
- Gender
- Date of birth
- Major
- Enrollment year
- Completed credits
- GPA
- Email

## How to Compile

Using g++:

```bash
g++ main.cpp hash_table.cpp sorting.cpp file_manager.cpp -o student_manager