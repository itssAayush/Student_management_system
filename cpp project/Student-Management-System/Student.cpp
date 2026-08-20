#include "Student.h"
#include "Utils.h"

#include <algorithm>
#include <iomanip>
#include <numeric>
#include <sstream>
#include <stdexcept>

Student::Student(int id, std::string name, int age, std::string department) : id_(id), name_(std::move(name)), age_(age), department_(std::move(department)) {
    if (id <= 0 || name_.empty() || age < 1 || department_.empty()) throw std::invalid_argument("Invalid student record.");
}
int Student::getId() const { return id_; } const std::string& Student::getName() const { return name_; } int Student::getAge() const { return age_; } const std::string& Student::getDepartment() const { return department_; }
const std::vector<std::string>& Student::getCourses() const { return courses_; } const std::map<std::string, double>& Student::getGrades() const { return grades_; }
void Student::setName(const std::string& name) { if (name.empty()) throw std::invalid_argument("Student name cannot be empty."); name_ = name; }
void Student::setAge(int age) { if (age < 1 || age > 150) throw std::out_of_range("Age must be between 1 and 150."); age_ = age; }
void Student::setDepartment(const std::string& department) { if (department.empty()) throw std::invalid_argument("Department cannot be empty."); department_ = department; }
bool Student::isEnrolledIn(const std::string& courseCode) const { return std::find(courses_.begin(), courses_.end(), courseCode) != courses_.end(); }
void Student::enrollIn(const std::string& courseCode) { if (isEnrolledIn(courseCode)) throw std::runtime_error("Student is already enrolled in this course."); courses_.push_back(courseCode); }
void Student::removeCourse(const std::string& courseCode) { auto it = std::find(courses_.begin(), courses_.end(), courseCode); if (it == courses_.end()) throw std::runtime_error("Student is not enrolled in this course."); courses_.erase(it); grades_.erase(courseCode); }
void Student::setGrade(const std::string& courseCode, double grade) { if (!isEnrolledIn(courseCode)) throw std::runtime_error("A grade can only be recorded for an enrolled course."); if (grade < 0 || grade > 100) throw std::out_of_range("Grade must be between 0 and 100."); grades_[courseCode] = grade; }
double Student::averageGrade() const { if (grades_.empty()) return -1; double total = 0; for (const auto& entry : grades_) total += entry.second; return total / grades_.size(); }

std::string Student::serialize() const {
    std::vector<std::string> gradeItems; for (const auto& [code, grade] : grades_) { std::ostringstream item; item << code << ':' << std::setprecision(12) << grade; gradeItems.push_back(item.str()); }
    return std::to_string(id_) + "|" + Utils::escapeField(name_) + "|" + std::to_string(age_) + "|" + Utils::escapeField(department_) + "|" + Utils::join(courses_, ";") + "|" + Utils::join(gradeItems, ";");
}

Student Student::deserialize(const std::string& line) {
    auto fields = Utils::splitEscaped(line, '|'); if (fields.size() != 6) throw std::runtime_error("Corrupted student record.");
    std::size_t used = 0; int id; int age; try { id = std::stoi(fields[0], &used); if (used != fields[0].size()) throw std::runtime_error("bad"); age = std::stoi(fields[2], &used); if (used != fields[2].size()) throw std::runtime_error("bad"); } catch (...) { throw std::runtime_error("Corrupted student number."); }
    Student result(id, fields[1], age, fields[3]);
    if (!fields[4].empty()) for (const auto& code : Utils::splitEscaped(fields[4], ';')) { if (!Utils::isValidCourseCode(code)) throw std::runtime_error("Corrupted course code in student record."); result.courses_.push_back(code); }
    if (!fields[5].empty()) for (const auto& item : Utils::splitEscaped(fields[5], ';')) { auto colon = item.rfind(':'); if (colon == std::string::npos) throw std::runtime_error("Corrupted grade entry."); std::string code = item.substr(0, colon); std::size_t gradeUsed = 0; double grade; try { grade = std::stod(item.substr(colon + 1), &gradeUsed); if (gradeUsed != item.size() - colon - 1) throw std::runtime_error("bad"); } catch (...) { throw std::runtime_error("Corrupted grade value."); } result.setGrade(code, grade); }
    return result;
}
