#include "file_manager.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

bool ensureFileExists(const string& filename) {
    try {
        filesystem::path filePath(filename);
        filesystem::path folderPath = filePath.parent_path();

        if (!folderPath.empty()) {
            filesystem::create_directories(folderPath);
        }
    }
    catch (...) {
        cerr << "Could not prepare folder for file: "
             << filename << '\n';
        return false;
    }

    ifstream inputFile(filename);

    if (inputFile.is_open()) {
        inputFile.close();
        return true;
    }

    ofstream outputFile(filename);

    if (!outputFile.is_open()) {
        cerr << "Could not create file: "
             << filename << '\n';
        return false;
    }

    outputFile.close();
    return true;
}

bool loadFromFile(
    studentMap& map,
    const string& filename
) {
    if (!ensureFileExists(filename)) {
        return false;
    }

    ifstream inputFile(filename);

    if (!inputFile.is_open()) {
        cerr << "Could not open file: "
             << filename << '\n';
        return false;
    }

    string line;
    int loadedCount = 0;

    while (getline(inputFile, line)) {
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);

        student s;

        string enrollmentYearText;
        string completedCreditsText;
        string gpaText;
        string extraText;

        if (
            !getline(ss, s.studentID, '|') ||
            !getline(ss, s.fullName, '|') ||
            !getline(ss, s.gender, '|') ||
            !getline(ss, s.dateOfBirth, '|') ||
            !getline(ss, s.major, '|') ||
            !getline(ss, enrollmentYearText, '|') ||
            !getline(ss, completedCreditsText, '|') ||
            !getline(ss, gpaText, '|') ||
            !getline(ss, s.email) ||
            getline(ss, extraText, '|')
        ) {
            cout << "Skipped an invalid student record.\n";
            continue;
        }

        if (
            s.studentID.empty() ||
            s.fullName.empty() ||
            s.gender.empty() ||
            s.dateOfBirth.empty() ||
            s.major.empty() ||
            enrollmentYearText.empty() ||
            completedCreditsText.empty() ||
            gpaText.empty() ||
            s.email.empty()
        ) {
            cout << "Skipped an invalid student record.\n";
            continue;
        }

        try {
            size_t usedCharacters = 0;

            s.enrollmentYear = stoi(enrollmentYearText, &usedCharacters);
            if (usedCharacters != enrollmentYearText.size()) {
                cout << "Skipped a record with invalid numbers.\n";
                continue;
            }

            s.total_CompleteCredits = stoi(completedCreditsText, &usedCharacters);
            if (usedCharacters != completedCreditsText.size()) {
                cout << "Skipped a record with invalid numbers.\n";
                continue;
            }

            s.gpa = stod(gpaText, &usedCharacters);
            if (usedCharacters != gpaText.size()) {
                cout << "Skipped a record with invalid numbers.\n";
                continue;
            }
        }
        catch (...) {
            cout << "Skipped a record with invalid numbers.\n";
            continue;
        }

        if (s.gpa < 0.0 || s.gpa > 10.0) {
            cout << "Skipped a record with invalid GPA.\n";
            continue;
        }

        addOrUpdateStudent(map, s);
        loadedCount++;
    }

    inputFile.close();

    cout << loadedCount
         << " student records loaded.\n";

    return true;
}

bool saveToFile(
    const studentMap& map,
    const string& filename
) {
    try {
        filesystem::path filePath(filename);
        filesystem::path folderPath = filePath.parent_path();

        if (!folderPath.empty()) {
            filesystem::create_directories(folderPath);
        }
    }
    catch (...) {
        cerr << "Could not prepare folder for file: "
             << filename << '\n';
        return false;
    }

    ofstream outputFile(filename, ios::out | ios::trunc);

    if (!outputFile.is_open()) {
        cerr << "Could not save file: "
             << filename << '\n';
        return false;
    }

    vector<student> students = getAll(map);

    outputFile << fixed << setprecision(2);

    for (const student& s : students) {
        outputFile
            << s.studentID << '|'
            << s.fullName << '|'
            << s.gender << '|'
            << s.dateOfBirth << '|'
            << s.major << '|'
            << s.enrollmentYear << '|'
            << s.total_CompleteCredits << '|'
            << s.gpa << '|'
            << s.email << '\n';
    }

    if (!outputFile.good()) {
        cerr << "Could not write all data to file: "
             << filename << '\n';
        outputFile.close();
        return false;
    }

    outputFile.close();

    if (!outputFile) {
        cerr << "Could not close file correctly: "
             << filename << '\n';
        return false;
    }

    return true;
}
