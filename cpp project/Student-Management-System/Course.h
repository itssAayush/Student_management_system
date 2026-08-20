#pragma once

#include <string>

class Course {
public:
    Course() = default;
    Course(std::string code, std::string name, int creditHours, std::string instructor);
    const std::string& getCode() const; const std::string& getName() const; int getCreditHours() const; const std::string& getInstructor() const;
    void setName(const std::string& name); void setCreditHours(int creditHours); void setInstructor(const std::string& instructor);
    std::string serialize() const; static Course deserialize(const std::string& line);
private: std::string code_; std::string name_; int creditHours_ = 0; std::string instructor_; };
