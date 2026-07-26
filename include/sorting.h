#ifndef SORTING_H
#define SORTING_H


#include <vector>
#include <string>
#include <student.h>
using namespace std;


void mergeSortByGPA(vector<student>& students);
void quickSortByName(vector<student>& students, int low, int high);
vector<student> filterByMajor(vector<student>& students, string major);
double calculateAverageGPA(vector<student>& students);

#endif
