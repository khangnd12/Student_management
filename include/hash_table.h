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


void initMap(studentMap& map, int size);
int hashFunc(const string& studentID, int capacity);
void addOrUpdateStudent (studentMap &map, const student& s);
student* searchStudent(studentMap &map, const string& studentID);
bool deleteStudent (studentMap &map, const string& studentID);
vector<student> getAll (const studentMap& map);
void clearMap(studentMap& map);

#endif
