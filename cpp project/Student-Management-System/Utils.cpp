#include "Utils.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace Utils {
std::string trim(const std::string& value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
}

std::string toLower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return value;
}

std::string escapeField(const std::string& value) {
    std::string output;
    for (char c : value) {
        if (c == '\\' || c == '|') output += '\\';
        if (c == '\n' || c == '\r') output += ' ';
        else output += c;
    }
    return output;
}

std::vector<std::string> splitEscaped(const std::string& value, char delimiter) {
    std::vector<std::string> parts;
    std::string current;
    bool escaped = false;
    for (char c : value) {
        if (escaped) { current += c; escaped = false; }
        else if (c == '\\') escaped = true;
        else if (c == delimiter) { parts.push_back(current); current.clear(); }
        else current += c;
    }
    if (escaped) throw std::runtime_error("Corrupted data: unfinished escape sequence.");
    parts.push_back(current);
    return parts;
}

std::string join(const std::vector<std::string>& values, const std::string& delimiter) {
    std::ostringstream out;
    for (std::size_t i = 0; i < values.size(); ++i) { if (i) out << delimiter; out << values[i]; }
    return out.str();
}

bool containsCaseInsensitive(const std::string& text, const std::string& query) { return toLower(text).find(toLower(query)) != std::string::npos; }

bool isValidCourseCode(const std::string& code) {
    if (code.empty() || code.size() > 24) return false;
    return std::all_of(code.begin(), code.end(), [](unsigned char c) { return std::isalnum(c) || c == '_' || c == '-'; });
}

std::string readOptionalLine(const std::string& prompt) { std::cout << prompt; std::string value; if (!std::getline(std::cin, value)) throw std::runtime_error("Input stream closed."); return trim(value); }
std::string readRequiredLine(const std::string& prompt) { std::string value = readOptionalLine(prompt); if (value.empty()) throw std::invalid_argument("A value is required."); return value; }

int readInt(const std::string& prompt, int minimum, int maximum) {
    std::string value = readRequiredLine(prompt); std::size_t used = 0; long parsed;
    try { parsed = std::stol(value, &used); } catch (...) { throw std::invalid_argument("Please enter a whole number."); }
    if (used != value.size() || parsed < minimum || parsed > maximum) throw std::out_of_range("Number must be between " + std::to_string(minimum) + " and " + std::to_string(maximum) + ".");
    return static_cast<int>(parsed);
}

double readDouble(const std::string& prompt, double minimum, double maximum) {
    std::string value = readRequiredLine(prompt); std::size_t used = 0; double parsed;
    try { parsed = std::stod(value, &used); } catch (...) { throw std::invalid_argument("Please enter a numeric value."); }
    if (used != value.size() || parsed < minimum || parsed > maximum) throw std::out_of_range("Value is outside the allowed range.");
    return parsed;
}

void pause() { std::cout << "\nPress Enter to continue..."; std::string ignored; std::getline(std::cin, ignored); }
void clearScreen() { std::cout << "\x1B[2J\x1B[H"; }
}
