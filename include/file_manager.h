#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "hash_table.h"
#include <string>

bool ensureFileExists(const std::string& filename);
bool loadFromFile(studentMap& map, const std::string& filename);
bool saveToFile(const studentMap& map, const std::string& filename);

#endif
