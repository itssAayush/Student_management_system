#include "Enrollment.h"
#include "Utils.h"

#include <stdexcept>

Enrollment::Enrollment(int studentId, std::string courseCode) : studentId_(studentId), courseCode_(std::move(courseCode)) { if (studentId_ <= 0 || !Utils::isValidCourseCode(courseCode_)) throw std::invalid_argument("Invalid enrollment record."); }
int Enrollment::getStudentId() const { return studentId_; } const std::string& Enrollment::getCourseCode() const { return courseCode_; }
std::string Enrollment::serialize() const { return std::to_string(studentId_) + "|" + courseCode_; }
Enrollment Enrollment::deserialize(const std::string& line) { auto fields = Utils::splitEscaped(line, '|'); if (fields.size() != 2) throw std::runtime_error("Corrupted enrollment record."); try { std::size_t used = 0; int id = std::stoi(fields[0], &used); if (used != fields[0].size()) throw std::runtime_error("bad"); return Enrollment(id, fields[1]); } catch (...) { throw std::runtime_error("Corrupted enrollment record."); } }
