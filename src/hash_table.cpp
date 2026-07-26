#include <hash_table.h>
#include <student.h>
#include <vector>
#include <iostream>

using namespace std;

void initMap(studentMap& map, int size) {
    if (size <= 0) {
        size = 1;
    }
    map.capacity = size;
    map.table.assign(size, nullptr);
}

int hashFunc(const string& studentID, int capacity) {
    unsigned long long hashValue = 0;

    for (char c : studentID) {
        hashValue = hashValue * 31 + static_cast<unsigned char>(c);
    }

    return static_cast<int>(hashValue % capacity);
}


void addOrUpdateStudent (studentMap &map, const student& s){
    int index = hashFunc(s.studentID, map.capacity);
    node* cur = map.table[index];
    while (cur){
        if (cur->data.studentID == s.studentID){
                cur->data.fullName = s.fullName;
                cur->data.gender = s.gender;
                cur->data.dateOfBirth = s.dateOfBirth;
                cur->data.major = s.major;
                cur->data.enrollmentYear = s.enrollmentYear; 
                cur->data.total_CompleteCredits = s.total_CompleteCredits;
                cur->data.gpa = s.gpa;
                cur->data.email = s.email;
                return;
        }
        cur = cur->next;
    }
    node* newNode = new node (s);
    newNode->next = map.table[index];
    map.table[index] = newNode;
}

student* searchStudent(studentMap &map, const string& studentID){
    int index = hashFunc(studentID, map.capacity);
    node* cur = map.table[index];
    while (cur){
        if (cur->data.studentID == studentID){
            return &(cur->data);
        }
        cur = cur->next;
    }
    return nullptr;
}

bool deleteStudent (studentMap &map, const string& studentID){
    int index = hashFunc(studentID, map.capacity);
    node* cur = map.table[index];
    node* prev = nullptr;
    while (cur){
        if (cur->data.studentID == studentID){
            if (!prev){
                map.table[index] = cur->next;
            } else {
                prev->next = cur->next;
            }
            delete cur;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

vector<student> getAll(const studentMap& map) {
    vector<student> allStudents;
    for (int i = 0; i < map.capacity; i++) {
        node* cur = map.table[i];
        while (cur != nullptr) {
            allStudents.push_back(cur->data);
            cur = cur->next;
        }
    }
    return allStudents;
}

void clearMap(studentMap& map) {
    for (int i = 0; i < map.capacity; i++) {
        node* cur = map.table[i];
        while (cur != nullptr) {
            node* nodeToDelete = cur;
            cur = cur->next;
            delete nodeToDelete;
        }
        map.table[i] = nullptr;
    }
    map.table.clear();
    map.capacity = 0;
}