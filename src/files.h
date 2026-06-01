#ifndef FILES_H
#define FILES_H

#include <fstream>
#include <sstream>
#include <stdexcept>
#include "string"

std::string readAllTextFromFile(const std::string& path) noexcept(false);
std::string readAllTextFromFile(const char* path) noexcept(false);

#endif
