#include "hash_table.h"
#include "sorting.h"
#include "student.h"
#include "file_manager.h"
#include <iomanip>
#include <cctype>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main() {
    studentMap map;
    initMap(map, 1000);
    string filename = "C:/Users/ASUS/C++_workspace/StudentManager/data/student.txt";

    if (ensureFileExists(filename)) {
        loadFromFile(map, filename);
    }

    int choice = -1;

    while (choice != 0) {
        cout << "\n===== Student Manager =====\n";
        cout << "1. Add a new student\n";
        cout << "2. Search for a student by ID\n";
        cout << "3. Update student information\n";
        cout << "4. Delete a student\n";
        cout << "5. Display all students\n";
        cout << "6. Sort students by GPA\n";
        cout << "7. Sort students by name\n";
        cout << "8. Filter students by major\n";
        cout << "9. Calculate average GPA\n";
        cout << "0. Exit (save)\n";
        cout << "Choose an option: ";

        if (!(cin >> choice)) {
            cout << "Invalid option. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            student s;

            cout << "Student ID: ";
            getline(cin, s.studentID);
            bool validStudentID = false;
            while (!validStudentID) {
                validStudentID = true;

                if (s.studentID.size() == 0) {
                    validStudentID = false;
                }

                for (int i = 0; i < static_cast<int>(s.studentID.size()); i++) {
                    if (!isdigit(static_cast<unsigned char>(s.studentID[i]))) {
                        validStudentID = false;
                    }
                }

                if (!validStudentID) {
                    cout << "Invalid student ID. Use numbers only: ";
                    getline(cin, s.studentID);
                }
            }

            cout << "Full name: ";
            getline(cin, s.fullName);

            cout << "Gender: ";
            getline(cin, s.gender);
            bool validGender = false;
            while (!validGender) {
                string genderCheck = s.gender;
                for (int i = 0; i < static_cast<int>(genderCheck.size()); i++) {
                    genderCheck[i] = static_cast<char>(tolower(static_cast<unsigned char>(genderCheck[i])));
                }

                if (genderCheck == "male") {
                    s.gender = "male";
                    validGender = true;
                } else if (genderCheck == "female") {
                    s.gender = "female";
                    validGender = true;
                } else {
                    cout << "Invalid gender. Enter male or female: ";
                    getline(cin, s.gender);
                }
            }

            cout << "Date of birth (dd-mm-yyyy, dd/mm/yyyy, or dd mm yyyy): ";
            getline(cin, s.dateOfBirth);
            bool validDate = false;
            int birthYear = 0;
            while (!validDate) {
                validDate = true;
                string dateInput = s.dateOfBirth;

                for (int i = 0; i < static_cast<int>(dateInput.size()); i++) {
                    if (dateInput[i] == '-' || dateInput[i] == '/') {
                        dateInput[i] = ' ';
                    }
                }

                int day = 0;
                int month = 0;
                int year = 0;
                char extra = '\0';
                stringstream dateStream(dateInput);

                if (!(dateStream >> day >> month >> year) || (dateStream >> extra)) {
                    validDate = false;
                } else {
                    bool leapYear = false;
                    if ((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0)) {
                        leapYear = true;
                    }

                    int maxDay = 31;
                    if (month == 4 || month == 6 || month == 9 || month == 11) {
                        maxDay = 30;
                    } else if (month == 2) {
                        if (leapYear) {
                            maxDay = 29;
                        } else {
                            maxDay = 28;
                        }
                    }

                    if (year < 1901 || year > 2007 || month < 1 || month > 12 || day < 1 || day > maxDay) {
                        validDate = false;
                    } else {
                        birthYear = year;
                    }
                }

                if (!validDate) {
                    cout << "Invalid date. Use dd-mm-yyyy, dd/mm/yyyy, or dd mm yyyy, year 1901 to 2007: ";
                    getline(cin, s.dateOfBirth);
                }
            }

            cout << "Major: ";
            getline(cin, s.major);

            cout << "Enrollment year: ";
            while (!(cin >> s.enrollmentYear) || s.enrollmentYear < 1950 || s.enrollmentYear > 2026 || s.enrollmentYear < birthYear + 16) {
                cout << "Please enter enrollment year from 1950 to 2026 and at least 16 years after birth year: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            cout << "Completed credits: ";
            while (!(cin >> s.total_CompleteCredits) || s.total_CompleteCredits < 0 || s.total_CompleteCredits >= 135) {
                cout << "Please enter credits from 0 to 134: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            cout << "GPA: ";
            while (!(cin >> s.gpa) || s.gpa < 0 || s.gpa > 10) {
                cout << "Please enter GPA from 0 to 10: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Email: ";
            getline(cin, s.email);
            bool validEmail = false;
            while (!validEmail) {
                int atCount = 0;
                int atIndex = -1;

                for (int i = 0; i < static_cast<int>(s.email.size()); i++) {
                    if (s.email[i] == '@') {
                        atCount++;
                        atIndex = i;
                    }
                }

                validEmail = true;
                if (atCount != 1) {
                    validEmail = false;
                } else if (atIndex <= 0) {
                    validEmail = false;
                } else if (atIndex >= static_cast<int>(s.email.size()) - 1) {
                    validEmail = false;
                } else {
                    bool hasDotAfterAt = false;

                    for (int i = 0; i < static_cast<int>(s.email.size()); i++) {
                        if (s.email[i] == ' ') {
                            validEmail = false;
                        }
                    }

                    for (int i = atIndex + 1; i < static_cast<int>(s.email.size()); i++) {
                        if (s.email[i] == '.') {
                            hasDotAfterAt = true;

                            if (i == atIndex + 1 || i == static_cast<int>(s.email.size()) - 1 || s.email[i - 1] == '.') {
                                validEmail = false;
                            }
                        }
                    }

                    if (!hasDotAfterAt) {
                        validEmail = false;
                    }
                }

                if (!validEmail) {
                    cout << "Invalid email. Use something@something.something, more dots allowed: ";
                    getline(cin, s.email);
                }
            }

            addOrUpdateStudent(map, s);
            cout << "Student added successfully.\n";
        } else if (choice == 2) {
            string studentID;
            cout << "Enter student ID: ";
            getline(cin, studentID);
            bool validStudentID = false;
            while (!validStudentID) {
                validStudentID = true;

                if (studentID.size() == 0) {
                    validStudentID = false;
                }

                for (int i = 0; i < static_cast<int>(studentID.size()); i++) {
                    if (!isdigit(static_cast<unsigned char>(studentID[i]))) {
                        validStudentID = false;
                    }
                }

                if (!validStudentID) {
                    cout << "Invalid student ID. Use numbers only: ";
                    getline(cin, studentID);
                }
            }

            student* foundStudent = searchStudent(map, studentID);

            if (foundStudent == nullptr) {
                cout << "Student not found.\n";
            } else {
                cout << left << setw(12) << "ID"
                     << setw(22) << "Name"
                     << setw(10) << "Gender"
                     << setw(15) << "Birth"
                     << setw(24) << "Major"
                     << setw(8) << "Year"
                     << setw(10) << "Credits"
                     << setw(8) << "GPA"
                     << "Email\n";

                cout << string(115, '-') << "\n";

                cout << left << setw(12) << foundStudent->studentID
                     << setw(22) << foundStudent->fullName
                     << setw(10) << foundStudent->gender
                     << setw(15) << foundStudent->dateOfBirth
                     << setw(24) << foundStudent->major
                     << setw(8) << foundStudent->enrollmentYear
                     << setw(10) << foundStudent->total_CompleteCredits
                     << setw(8) << fixed << setprecision(2) << foundStudent->gpa
                     << foundStudent->email << "\n";
            }
        } else if (choice == 3) {
            string studentID;
            cout << "Enter student ID to update: ";
            getline(cin, studentID);
            bool validStudentID = false;
            while (!validStudentID) {
                validStudentID = true;

                if (studentID.size() == 0) {
                    validStudentID = false;
                }

                for (int i = 0; i < static_cast<int>(studentID.size()); i++) {
                    if (!isdigit(static_cast<unsigned char>(studentID[i]))) {
                        validStudentID = false;
                    }
                }

                if (!validStudentID) {
                    cout << "Invalid student ID. Use numbers only: ";
                    getline(cin, studentID);
                }
            }

            student* foundStudent = searchStudent(map, studentID);

            if (foundStudent == nullptr) {
                cout << "Student not found.\n";
            } else {
                student s;
                s.studentID = studentID;

                cout << "Enter new student information.\n";

                cout << "Full name: ";
                getline(cin, s.fullName);

                cout << "Gender: ";
                getline(cin, s.gender);
                bool validGender = false;
                while (!validGender) {
                    string genderCheck = s.gender;
                    for (int i = 0; i < static_cast<int>(genderCheck.size()); i++) {
                        genderCheck[i] = static_cast<char>(tolower(static_cast<unsigned char>(genderCheck[i])));
                    }

                    if (genderCheck == "male") {
                        s.gender = "male";
                        validGender = true;
                    } else if (genderCheck == "female") {
                        s.gender = "female";
                        validGender = true;
                    } else {
                        cout << "Invalid gender. Enter male or female: ";
                        getline(cin, s.gender);
                    }
                }

                cout << "Date of birth (dd-mm-yyyy, dd/mm/yyyy, or dd mm yyyy): ";
                getline(cin, s.dateOfBirth);
                bool validDate = false;
                int birthYear = 0;
                while (!validDate) {
                    validDate = true;
                    string dateInput = s.dateOfBirth;

                    for (int i = 0; i < static_cast<int>(dateInput.size()); i++) {
                        if (dateInput[i] == '-' || dateInput[i] == '/') {
                            dateInput[i] = ' ';
                        }
                    }

                    int day = 0;
                    int month = 0;
                    int year = 0;
                    char extra = '\0';
                    stringstream dateStream(dateInput);

                    if (!(dateStream >> day >> month >> year) || (dateStream >> extra)) {
                        validDate = false;
                    } else {
                        bool leapYear = false;
                        if ((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0)) {
                            leapYear = true;
                        }

                        int maxDay = 31;
                        if (month == 4 || month == 6 || month == 9 || month == 11) {
                            maxDay = 30;
                        } else if (month == 2) {
                            if (leapYear) {
                                maxDay = 29;
                            } else {
                                maxDay = 28;
                            }
                        }

                        if (year < 1901 || year > 2007 || month < 1 || month > 12 || day < 1 || day > maxDay) {
                            validDate = false;
                        } else {
                            birthYear = year;
                        }
                    }

                    if (!validDate) {
                        cout << "Invalid date. Use dd-mm-yyyy, dd/mm/yyyy, or dd mm yyyy, year 1901 to 2007: ";
                        getline(cin, s.dateOfBirth);
                    }
                }

                cout << "Major: ";
                getline(cin, s.major);

                cout << "Enrollment year: ";
                while (!(cin >> s.enrollmentYear) || s.enrollmentYear < 1950 || s.enrollmentYear > 2026 || s.enrollmentYear < birthYear + 16) {
                    cout << "Please enter enrollment year from 1950 to 2026 and at least 16 years after birth year: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }

                cout << "Completed credits: ";
                while (!(cin >> s.total_CompleteCredits) || s.total_CompleteCredits < 0 || s.total_CompleteCredits >= 135) {
                    cout << "Please enter credits from 0 to 134: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }

                cout << "GPA: ";
                while (!(cin >> s.gpa) || s.gpa < 0 || s.gpa > 10) {
                    cout << "Please enter GPA from 0 to 10: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Email: ";
                getline(cin, s.email);
                bool validEmail = false;
                while (!validEmail) {
                    int atCount = 0;
                    int atIndex = -1;

                    for (int i = 0; i < static_cast<int>(s.email.size()); i++) {
                        if (s.email[i] == '@') {
                            atCount++;
                            atIndex = i;
                        }
                    }

                    validEmail = true;
                    if (atCount != 1) {
                        validEmail = false;
                    } else if (atIndex <= 0) {
                        validEmail = false;
                    } else if (atIndex >= static_cast<int>(s.email.size()) - 1) {
                        validEmail = false;
                    } else {
                        bool hasDotAfterAt = false;

                        for (int i = 0; i < static_cast<int>(s.email.size()); i++) {
                            if (s.email[i] == ' ') {
                                validEmail = false;
                            }
                        }

                        for (int i = atIndex + 1; i < static_cast<int>(s.email.size()); i++) {
                            if (s.email[i] == '.') {
                                hasDotAfterAt = true;

                                if (i == atIndex + 1 || i == static_cast<int>(s.email.size()) - 1 || s.email[i - 1] == '.') {
                                    validEmail = false;
                                }
                            }
                        }

                        if (!hasDotAfterAt) {
                            validEmail = false;
                        }
                    }

                    if (!validEmail) {
                        cout << "Invalid email. Use something@something.something, more dots allowed: ";
                        getline(cin, s.email);
                    }
                }

                addOrUpdateStudent(map, s);
                cout << "Student updated successfully.\n";
            }
        } else if (choice == 4) {
            string studentID;
            cout << "Enter student ID to delete: ";
            getline(cin, studentID);
            bool validStudentID = false;
            while (!validStudentID) {
                validStudentID = true;

                if (studentID.size() == 0) {
                    validStudentID = false;
                }

                for (int i = 0; i < static_cast<int>(studentID.size()); i++) {
                    if (!isdigit(static_cast<unsigned char>(studentID[i]))) {
                        validStudentID = false;
                    }
                }

                if (!validStudentID) {
                    cout << "Invalid student ID. Use numbers only: ";
                    getline(cin, studentID);
                }
            }

            if (deleteStudent(map, studentID)) {
                cout << "Student deleted successfully.\n";
            } else {
                cout << "Student not found.\n";
            }
        } else if (choice == 5 || choice == 6 || choice == 7 || choice == 8) {
            vector<student> students = getAll(map);

            if (choice == 6) {
                mergeSortByGPA(students);
            } else if (choice == 7) {
                if (students.size() > 0) {
                    quickSortByName(students, 0, static_cast<int>(students.size()) - 1);
                }
            } else if (choice == 8) {
                string major;
                cout << "Enter major: ";
                getline(cin, major);

                students = filterByMajor(students, major);
            }

            if (students.size() == 0) {
                cout << "No students found.\n";
            } else {
                cout << left << setw(12) << "ID"
                     << setw(22) << "Name"
                     << setw(10) << "Gender"
                     << setw(15) << "Birth"
                     << setw(24) << "Major"
                     << setw(8) << "Year"
                     << setw(10) << "Credits"
                     << setw(8) << "GPA"
                     << "Email\n";

                cout << string(115, '-') << "\n";

                int size = static_cast<int>(students.size());
                for (int i = 0; i < size; i++) {
                    cout << left << setw(12) << students[i].studentID
                         << setw(22) << students[i].fullName
                         << setw(10) << students[i].gender
                         << setw(15) << students[i].dateOfBirth
                         << setw(24) << students[i].major
                         << setw(8) << students[i].enrollmentYear
                         << setw(10) << students[i].total_CompleteCredits
                         << setw(8) << fixed << setprecision(2) << students[i].gpa
                         << students[i].email << "\n";
                }
            }
        } else if (choice == 9) {
            vector<student> students = getAll(map);
            double averageGPA = calculateAverageGPA(students);
            cout << "Average GPA: " << fixed << setprecision(2) << averageGPA << "\n";
        } else if (choice == 0) {
            if (saveToFile(map, filename)) {
                cout << "Data saved to " << filename << "\n";
            }
            cout << "Goodbye.\n";
        } else {
            cout << "Invalid option. Please try again.\n";
        }
    }

    clearMap(map);

    return 0;
}
