#include "sorting.h"
#include <vector>

using namespace std;

void mergeByGPA(vector<student>& students, vector<student>& leftSide, vector<student>& rightSide) {
    int i = 0; int j = 0; int k = 0;
    int leftSize = static_cast<int>(leftSide.size());
    int rightSize = static_cast<int>(rightSide.size());

    while (i < leftSize && j < rightSize) {
        if (leftSide[i].gpa <= rightSide[j].gpa) {
            students[k] = leftSide[i];
            i++;
        } else {
            students[k] = rightSide[j];
            j++;
        }
        k++;
    }

    while (i < leftSize) {
        students[k] = leftSide[i];
        i++;
        k++;
    }

    while (j < rightSize) {
        students[k] = rightSide[j];
        j++;
        k++;
    }
}

void mergeSortByGPA(vector<student>& students) {
    if (students.size() <= 1) {
        return;
    }
    vector<student> leftSide;
    vector<student> rightSide;
    int mid = static_cast<int>(students.size()) / 2;
    int size = static_cast<int>(students.size());

    for (int i = 0; i < mid; i++) {
        leftSide.push_back(students[i]);
    }
    for (int i = mid; i < size; i++) {
        rightSide.push_back(students[i]);
    }
    mergeSortByGPA(leftSide);
    mergeSortByGPA(rightSide);
    mergeByGPA(students, leftSide, rightSide);
}

int partitionByName(vector<student>& students, int low, int high) {
    string pivot = students[high].fullName;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (students[j].fullName <= pivot) {
            i++;
            student temp = students[i];
            students[i] = students[j];
            students[j] = temp;
        }
    }
    student temp = students[i + 1];
    students[i + 1] = students[high];
    students[high] = temp;
    return i + 1;
}

void quickSortByName(vector<student>& students, int low, int high) {
    if (low < high) {
        int pivotIndex = partitionByName(students, low, high);
        quickSortByName(students, low, pivotIndex - 1);
        quickSortByName(students, pivotIndex + 1, high);
    }
}

vector<student> filterByMajor(vector<student>& students, string major) {
    vector<student> filteredStudents;
    int size = static_cast<int>(students.size());

    for (int i = 0; i < size; i++) {
        if (students[i].major == major) {
            filteredStudents.push_back(students[i]);
        }
    }
    return filteredStudents;
}

double calculateAverageGPA(vector<student>& students) {
    if (students.size() == 0) {
        return 0.0;
    }
    double totalGPA = 0.0;
    int size = static_cast<int>(students.size());

    for (int i = 0; i < size; i++) {
        totalGPA = totalGPA + students[i].gpa;
    }
    return totalGPA / size;
}
