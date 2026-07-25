#ifndef HASH_TABLE_H
#define HASH_TABLE_H


#include <vector>
#include <student.h>
#include <string>
using namespace std;


const int size = 1000;


int hashFunc(const string& studentID);
bool addStudent (vector<student> Hash_map, const student& student);
student* searchStudent(vector<student> Hash_map, const string& studentID);
bool deleteStudent (vector<student> Hash_map, const string& studentID);
vector<student> getAll (vector<student> Hash_map);

#endif
