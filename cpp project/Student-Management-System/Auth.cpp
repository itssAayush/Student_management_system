#include "Auth.h"
#include "Utils.h"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <thread>

Auth::Auth(std::string credentialPath) : credentialPath_(std::move(credentialPath)) { loadOrCreate(); }
std::string Auth::hashPassword(const std::string& password) {
    // Demonstration-only salted FNV-style hash. It is deliberately not a replacement for a real password hash such as Argon2/bcrypt.
    constexpr unsigned long long offset = 1469598103934665603ULL; constexpr unsigned long long prime = 1099511628211ULL;
    unsigned long long hash = offset; const std::string salted = "SMS-demo-salt-v1|" + password + "|end";
    for (unsigned char c : salted) { hash ^= c; hash *= prime; hash ^= (hash >> 29); }
    std::ostringstream out; out << std::hex << std::setw(16) << std::setfill('0') << hash; return out.str();
}
void Auth::loadOrCreate() {
    std::filesystem::path path(credentialPath_); std::error_code error; if (path.has_parent_path()) std::filesystem::create_directories(path.parent_path(), error); if (error) throw std::runtime_error("Cannot create credential directory: " + error.message());
    if (!std::filesystem::exists(credentialPath_)) { username_ = "admin"; passwordHash_ = hashPassword("admin123"); save(); return; }
    std::ifstream file(credentialPath_); if (!file) throw std::runtime_error("Cannot open credential file."); std::string line; if (!std::getline(file, line)) throw std::runtime_error("Credential file is empty or corrupted."); auto fields = Utils::splitEscaped(line, '|'); if (fields.size() != 2 || fields[0].empty() || fields[1].empty()) throw std::runtime_error("Credential file is corrupted."); username_ = fields[0]; passwordHash_ = fields[1];
}
void Auth::save() const { std::ofstream file(credentialPath_, std::ios::trunc); if (!file) throw std::runtime_error("Cannot write credential file."); file << Utils::escapeField(username_) << '|' << passwordHash_ << '\n'; if (!file) throw std::runtime_error("Unable to save credentials."); }
bool Auth::login() {
    constexpr int maxAttempts = 3;
    for (int attempt = 1; attempt <= maxAttempts; ++attempt) {
        std::cout << "\nAdmin login (attempt " << attempt << '/' << maxAttempts << ")\n";
        std::string username = Utils::readRequiredLine("Username: "); std::string password = Utils::readRequiredLine("Password: ");
        if (username == username_ && hashPassword(password) == passwordHash_) return true;
        std::cout << "Invalid username or password.\n";
    }
    std::cout << "Too many failed attempts. Please wait 5 seconds before trying again.\n";
    std::this_thread::sleep_for(std::chrono::seconds(5)); return false;
}
void Auth::changePassword() {
    std::string current = Utils::readRequiredLine("Current password: "); if (hashPassword(current) != passwordHash_) throw std::runtime_error("Current password is incorrect.");
    std::string next = Utils::readRequiredLine("New password (at least 6 characters): "); if (next.size() < 6) throw std::invalid_argument("New password must have at least 6 characters.");
    std::string confirm = Utils::readRequiredLine("Confirm new password: "); if (next != confirm) throw std::runtime_error("Password confirmation does not match."); passwordHash_ = hashPassword(next); save();
}
