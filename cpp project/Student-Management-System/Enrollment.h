#pragma once

#include <string>

class Enrollment {
public:
    Enrollment() = default;
    Enrollment(int studentId, std::string courseCode);
    int getStudentId() const; const std::string& getCourseCode() const;
    std::string serialize() const; static Enrollment deserialize(const std::string& line);
private: int studentId_ = 0; std::string courseCode_; };
