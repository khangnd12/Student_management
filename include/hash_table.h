#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <vector>
#include <student.h>
#include <string>
using namespace std;

struct node {
    student data;
    node* next;
    node(student s): data(s), next(nullptr) {}
};

struct studentMap{
    int capacity;
    vector<node*> table;
};

const int capacity = 1000;


int hashFunc(const string& studentID);
bool addStudent (studentMap &map, const student& student);
student* searchStudent(const studentMap &map, const string& studentID);
bool deleteStudent (studentMap &map, const string& studentID);
vector<student> getAll (studentMap &map);

#endif
