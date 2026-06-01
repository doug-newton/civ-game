#include "files.h"

std::string readAllTextFromFile(const std::string& path) noexcept(false) {
	return readAllTextFromFile(path.c_str());
}

std::string readAllTextFromFile(const char* path) noexcept(false) {
	std::stringstream ss;
	std::ifstream file(path);

	if (!file.is_open()) {
		std::stringstream error;
		error << "file not found: " << path;
		throw std::runtime_error(error.str());
	}

	ss << file.rdbuf();
	file.close();

	return ss.str();
}
