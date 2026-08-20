#pragma once

#include <string>

class Auth {
public:
    explicit Auth(std::string credentialPath = "data/admin.txt");
    bool login();
    void changePassword();
private:
    std::string credentialPath_; std::string username_; std::string passwordHash_;
    static std::string hashPassword(const std::string& password);
    void loadOrCreate(); void save() const;
};
