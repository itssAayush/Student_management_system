#include "Database.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace {
template <typename T, typename Parser>
std::vector<T> loadRecords(const std::string& path, Parser parser) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Unable to open " + path + " for reading.");
    std::vector<T> records; std::string line; int lineNumber = 0;
    while (std::getline(file, line)) { ++lineNumber; if (line.empty()) continue; try { records.push_back(parser(line)); } catch (const std::exception& error) { throw std::runtime_error(path + ", line " + std::to_string(lineNumber) + ": " + error.what()); } }
    if (file.bad()) throw std::runtime_error("I/O failure while reading " + path + ".");
    return records;
}
template <typename T>
void saveRecords(const std::string& path, const std::vector<T>& records) {
    std::ofstream file(path, std::ios::trunc);
    if (!file) throw std::runtime_error("Unable to open " + path + " for writing.");
    for (const auto& record : records) file << record.serialize() << '\n';
    if (!file) throw std::runtime_error("I/O failure while writing " + path + ".");
}
}

Database::Database(std::string dataDirectory) : directory_(std::move(dataDirectory)) { load(); }
std::string Database::studentsPath() const { return directory_ + "/students.txt"; } std::string Database::coursesPath() const { return directory_ + "/courses.txt"; } std::string Database::enrollmentsPath() const { return directory_ + "/enrollments.txt"; }
void Database::load() {
    std::error_code error; std::filesystem::create_directories(directory_, error); if (error) throw std::runtime_error("Cannot create data directory: " + error.message());
    for (const auto& path : {studentsPath(), coursesPath(), enrollmentsPath()}) { if (!std::filesystem::exists(path)) { std::ofstream create(path); if (!create) throw std::runtime_error("Cannot create data file: " + path); } }
    students_ = loadRecords<Student>(studentsPath(), Student::deserialize); courses_ = loadRecords<Course>(coursesPath(), Course::deserialize); enrollments_ = loadRecords<Enrollment>(enrollmentsPath(), Enrollment::deserialize);
    validateRelations();
}
const std::vector<Student>& Database::students() const { return students_; } const std::vector<Course>& Database::courses() const { return courses_; }
Student& Database::findStudent(int id) { auto it = std::find_if(students_.begin(), students_.end(), [id](const Student& item) { return item.getId() == id; }); if (it == students_.end()) throw std::runtime_error("Student ID " + std::to_string(id) + " does not exist."); return *it; }
const Student& Database::findStudent(int id) const { return const_cast<Database*>(this)->findStudent(id); }
Course& Database::findCourse(const std::string& code) { auto it = std::find_if(courses_.begin(), courses_.end(), [&code](const Course& item) { return item.getCode() == code; }); if (it == courses_.end()) throw std::runtime_error("Course " + code + " does not exist."); return *it; }
const Course& Database::findCourse(const std::string& code) const { return const_cast<Database*>(this)->findCourse(code); }
void Database::saveAll() const { saveRecords(studentsPath(), students_); saveRecords(coursesPath(), courses_); saveRecords(enrollmentsPath(), enrollments_); }
void Database::validateRelations() const {
    for (std::size_t i = 0; i < students_.size(); ++i) { for (std::size_t j = i + 1; j < students_.size(); ++j) if (students_[i].getId() == students_[j].getId()) throw std::runtime_error("Duplicate student ID in data file."); }
    for (std::size_t i = 0; i < courses_.size(); ++i) { for (std::size_t j = i + 1; j < courses_.size(); ++j) if (courses_[i].getCode() == courses_[j].getCode()) throw std::runtime_error("Duplicate course code in data file."); }
    for (const auto& enrollment : enrollments_) { const Student& student = findStudent(enrollment.getStudentId()); findCourse(enrollment.getCourseCode()); if (!student.isEnrolledIn(enrollment.getCourseCode())) throw std::runtime_error("Enrollment file and student file disagree."); }
    for (const auto& student : students_) for (const auto& code : student.getCourses()) { findCourse(code); auto it = std::find_if(enrollments_.begin(), enrollments_.end(), [&student, &code](const Enrollment& e) { return e.getStudentId() == student.getId() && e.getCourseCode() == code; }); if (it == enrollments_.end()) throw std::runtime_error("Student file and enrollment file disagree."); }
}
int Database::addStudent(const std::string& name, int age, const std::string& department) { int nextId = 1; for (const auto& item : students_) nextId = std::max(nextId, item.getId() + 1); students_.emplace_back(nextId, name, age, department); saveAll(); return nextId; }
void Database::updateStudent(int id, const std::string& name, int age, const std::string& department) { auto& student = findStudent(id); student.setName(name); student.setAge(age); student.setDepartment(department); saveAll(); }
void Database::deleteStudent(int id) { findStudent(id); students_.erase(std::remove_if(students_.begin(), students_.end(), [id](const Student& item) { return item.getId() == id; }), students_.end()); enrollments_.erase(std::remove_if(enrollments_.begin(), enrollments_.end(), [id](const Enrollment& item) { return item.getStudentId() == id; }), enrollments_.end()); saveAll(); }
void Database::addCourse(const std::string& code, const std::string& name, int creditHours, const std::string& instructor) { for (const auto& item : courses_) if (item.getCode() == code) throw std::runtime_error("Course code already exists."); courses_.emplace_back(code, name, creditHours, instructor); saveAll(); }
void Database::updateCourse(const std::string& code, const std::string& name, int creditHours, const std::string& instructor) { auto& course = findCourse(code); course.setName(name); course.setCreditHours(creditHours); course.setInstructor(instructor); saveAll(); }
void Database::deleteCourse(const std::string& code) { findCourse(code); for (auto& student : students_) if (student.isEnrolledIn(code)) student.removeCourse(code); courses_.erase(std::remove_if(courses_.begin(), courses_.end(), [&code](const Course& item) { return item.getCode() == code; }), courses_.end()); enrollments_.erase(std::remove_if(enrollments_.begin(), enrollments_.end(), [&code](const Enrollment& item) { return item.getCourseCode() == code; }), enrollments_.end()); saveAll(); }
void Database::enroll(int studentId, const std::string& courseCode) { auto& student = findStudent(studentId); findCourse(courseCode); student.enrollIn(courseCode); enrollments_.emplace_back(studentId, courseCode); saveAll(); }
void Database::removeEnrollment(int studentId, const std::string& courseCode) { auto& student = findStudent(studentId); student.removeCourse(courseCode); auto before = enrollments_.size(); enrollments_.erase(std::remove_if(enrollments_.begin(), enrollments_.end(), [studentId, &courseCode](const Enrollment& item) { return item.getStudentId() == studentId && item.getCourseCode() == courseCode; }), enrollments_.end()); if (before == enrollments_.size()) throw std::runtime_error("Enrollment record is missing."); saveAll(); }
void Database::recordGrade(int studentId, const std::string& courseCode, double grade) { auto& student = findStudent(studentId); findCourse(courseCode); student.setGrade(courseCode, grade); saveAll(); }
std::vector<const Student*> Database::enrolledStudents(const std::string& courseCode) const { findCourse(courseCode); std::vector<const Student*> result; for (const auto& student : students_) if (student.isEnrolledIn(courseCode)) result.push_back(&student); return result; }
