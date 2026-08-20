#pragma once

#include <string>
#include <vector>

namespace Utils {
std::string trim(const std::string& value);
std::string toLower(std::string value);
std::string escapeField(const std::string& value);
std::vector<std::string> splitEscaped(const std::string& value, char delimiter);
std::string join(const std::vector<std::string>& values, const std::string& delimiter);
bool containsCaseInsensitive(const std::string& text, const std::string& query);
bool isValidCourseCode(const std::string& code);

std::string readRequiredLine(const std::string& prompt);
std::string readOptionalLine(const std::string& prompt);
int readInt(const std::string& prompt, int minimum, int maximum);
double readDouble(const std::string& prompt, double minimum, double maximum);
void pause();
void clearScreen();
}
