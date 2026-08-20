#pragma once

#include <map>
#include <string>
#include <vector>

class Student {
public:
    Student() = default;
    Student(int id, std::string name, int age, std::string department);
    int getId() const; const std::string& getName() const; int getAge() const; const std::string& getDepartment() const;
    const std::vector<std::string>& getCourses() const; const std::map<std::string, double>& getGrades() const;
    void setName(const std::string& name); void setAge(int age); void setDepartment(const std::string& department);
    void enrollIn(const std::string& courseCode); void removeCourse(const std::string& courseCode);
    bool isEnrolledIn(const std::string& courseCode) const;
    void setGrade(const std::string& courseCode, double grade); double averageGrade() const;
    std::string serialize() const; static Student deserialize(const std::string& line);
private:
    int id_ = 0; std::string name_; int age_ = 0; std::string department_;
    std::vector<std::string> courses_; std::map<std::string, double> grades_;
};
