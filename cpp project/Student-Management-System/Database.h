#pragma once

#include "Course.h"
#include "Enrollment.h"
#include "Student.h"

#include <string>
#include <vector>

class Database {
public:
    explicit Database(std::string dataDirectory = "data");
    void load();
    const std::vector<Student>& students() const; const std::vector<Course>& courses() const;
    Student& findStudent(int id); const Student& findStudent(int id) const;
    Course& findCourse(const std::string& code); const Course& findCourse(const std::string& code) const;
    int addStudent(const std::string& name, int age, const std::string& department);
    void updateStudent(int id, const std::string& name, int age, const std::string& department);
    void deleteStudent(int id);
    void addCourse(const std::string& code, const std::string& name, int creditHours, const std::string& instructor);
    void updateCourse(const std::string& code, const std::string& name, int creditHours, const std::string& instructor);
    void deleteCourse(const std::string& code);
    void enroll(int studentId, const std::string& courseCode); void removeEnrollment(int studentId, const std::string& courseCode);
    void recordGrade(int studentId, const std::string& courseCode, double grade);
    std::vector<const Student*> enrolledStudents(const std::string& courseCode) const;
private:
    std::string directory_; std::vector<Student> students_; std::vector<Course> courses_; std::vector<Enrollment> enrollments_;
    std::string studentsPath() const; std::string coursesPath() const; std::string enrollmentsPath() const;
    void saveAll() const; void validateRelations() const;
};
