#include "Auth.h"
#include "Database.h"
#include "Utils.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace {
void printStudent(const Student& student) {
    std::cout << "\nID: " << student.getId() << "\nName: " << student.getName() << "\nAge: " << student.getAge() << "\nDepartment: " << student.getDepartment() << "\nCourses: ";
    if (student.getCourses().empty()) std::cout << "None"; else std::cout << Utils::join(student.getCourses(), ", ");
    std::cout << "\nGrades: "; if (student.getGrades().empty()) std::cout << "None"; else { bool first = true; for (const auto& [course, grade] : student.getGrades()) { if (!first) std::cout << ", "; std::cout << course << '=' << std::fixed << std::setprecision(2) << grade; first = false; } }
    const double average = student.averageGrade(); std::cout << "\nAverage grade: " << (average < 0 ? std::string("N/A") : std::to_string(average)) << "\n";
}
void printStudents(const std::vector<const Student*>& students) {
    if (students.empty()) { std::cout << "No students found.\n"; return; }
    std::cout << std::left << std::setw(6) << "ID" << std::setw(28) << "Name" << std::setw(8) << "Age" << std::setw(20) << "Department" << "Average\n";
    std::cout << std::string(74, '-') << '\n';
    for (const auto* student : students) { double average = student->averageGrade(); std::cout << std::left << std::setw(6) << student->getId() << std::setw(28) << student->getName().substr(0, 27) << std::setw(8) << student->getAge() << std::setw(20) << student->getDepartment().substr(0, 19); if (average < 0) std::cout << "N/A"; else std::cout << std::fixed << std::setprecision(2) << average; std::cout << '\n'; }
}
std::vector<const Student*> allStudents(const Database& db) { std::vector<const Student*> result; for (const auto& student : db.students()) result.push_back(&student); return result; }
void listCourses(const Database& db) { if (db.courses().empty()) { std::cout << "No courses found.\n"; return; } for (const auto& course : db.courses()) std::cout << course.getCode() << " | " << course.getName() << " | " << course.getCreditHours() << " credit(s) | " << course.getInstructor() << '\n'; }
void studentMenu(Database& db) {
    for (;;) {
        std::cout << "\n--- Student Management ---\n1. Add student\n2. View student by ID\n3. List students\n4. Update student\n5. Delete student\n6. Search by name\n7. Sort students\n0. Back\n";
        try { int choice = Utils::readInt("Choice: ", 0, 7); if (choice == 0) return;
            if (choice == 1) { int id = db.addStudent(Utils::readRequiredLine("Name: "), Utils::readInt("Age: ", 1, 150), Utils::readRequiredLine("Department: ")); std::cout << "Student added with ID " << id << ".\n"; }
            else if (choice == 2) printStudent(db.findStudent(Utils::readInt("Student ID: ", 1, 1000000000)));
            else if (choice == 3) printStudents(allStudents(db));
            else if (choice == 4) { int id = Utils::readInt("Student ID: ", 1, 1000000000); db.updateStudent(id, Utils::readRequiredLine("New name: "), Utils::readInt("New age: ", 1, 150), Utils::readRequiredLine("New department: ")); std::cout << "Student updated.\n"; }
            else if (choice == 5) { int id = Utils::readInt("Student ID: ", 1, 1000000000); std::string confirm = Utils::readRequiredLine("Type DELETE to confirm: "); if (confirm != "DELETE") throw std::runtime_error("Deletion cancelled."); db.deleteStudent(id); std::cout << "Student deleted.\n"; }
            else if (choice == 6) { std::string query = Utils::readRequiredLine("Name to search for: "); std::vector<const Student*> results; for (const auto& student : db.students()) if (Utils::containsCaseInsensitive(student.getName(), query)) results.push_back(&student); printStudents(results); }
            else { auto results = allStudents(db); int field = Utils::readInt("Sort by: 1. ID  2. Name  3. Grade: ", 1, 3); int direction = Utils::readInt("Direction: 1. Ascending  2. Descending: ", 1, 2); std::sort(results.begin(), results.end(), [field, direction](const Student* a, const Student* b) { double left; double right; if (field == 1) { left = a->getId(); right = b->getId(); } else if (field == 2) { const auto an = Utils::toLower(a->getName()); const auto bn = Utils::toLower(b->getName()); if (an != bn) return direction == 1 ? an < bn : an > bn; left = a->getId(); right = b->getId(); } else { left = a->averageGrade(); right = b->averageGrade(); } if (left == right) return a->getId() < b->getId(); return direction == 1 ? left < right : left > right; }); printStudents(results); }
        } catch (const std::exception& error) { std::cout << "Error: " << error.what() << '\n'; } Utils::pause();
    }
}
void courseMenu(Database& db) {
    for (;;) { std::cout << "\n--- Course Management ---\n1. Add course\n2. View all courses\n3. View course details\n4. Update course\n5. Delete course\n0. Back\n"; try { int choice = Utils::readInt("Choice: ", 0, 5); if (choice == 0) return;
        if (choice == 1) { std::string code = Utils::readRequiredLine("Course code (letters, numbers, _ or -): "); if (!Utils::isValidCourseCode(code)) throw std::invalid_argument("Invalid course code."); db.addCourse(code, Utils::readRequiredLine("Course name: "), Utils::readInt("Credit hours: ", 1, 12), Utils::readRequiredLine("Instructor: ")); std::cout << "Course added.\n"; }
        else if (choice == 2) listCourses(db);
        else if (choice == 3) { const auto& course = db.findCourse(Utils::readRequiredLine("Course code: ")); std::cout << course.getCode() << " - " << course.getName() << "\nCredits: " << course.getCreditHours() << "\nInstructor: " << course.getInstructor() << '\n'; printStudents(db.enrolledStudents(course.getCode())); }
        else if (choice == 4) { std::string code = Utils::readRequiredLine("Course code: "); db.updateCourse(code, Utils::readRequiredLine("New course name: "), Utils::readInt("New credit hours: ", 1, 12), Utils::readRequiredLine("New instructor: ")); std::cout << "Course updated.\n"; }
        else { std::string code = Utils::readRequiredLine("Course code: "); if (Utils::readRequiredLine("Type DELETE to confirm: ") != "DELETE") throw std::runtime_error("Deletion cancelled."); db.deleteCourse(code); std::cout << "Course deleted.\n"; }
    } catch (const std::exception& error) { std::cout << "Error: " << error.what() << '\n'; } Utils::pause(); }
}
void enrollmentMenu(Database& db) {
    for (;;) { std::cout << "\n--- Enrollment and Grades ---\n1. Enroll student\n2. Remove enrollment\n3. Record/update grade\n4. View students in course\n0. Back\n"; try { int choice = Utils::readInt("Choice: ", 0, 4); if (choice == 0) return; int id = Utils::readInt("Student ID: ", 1, 1000000000); std::string code = Utils::readRequiredLine("Course code: "); if (choice == 1) { db.enroll(id, code); std::cout << "Student enrolled.\n"; } else if (choice == 2) { db.removeEnrollment(id, code); std::cout << "Enrollment removed.\n"; } else if (choice == 3) { db.recordGrade(id, code, Utils::readDouble("Grade (0-100): ", 0, 100)); std::cout << "Grade saved.\n"; } else printStudents(db.enrolledStudents(code)); } catch (const std::exception& error) { std::cout << "Error: " << error.what() << '\n'; } Utils::pause(); }
}
void reports(const Database& db) {
    std::cout << "\n--- Reports ---\nTotal students: " << db.students().size() << "\nTotal courses: " << db.courses().size() << "\n\nAverage grade per course:\n";
    for (const auto& course : db.courses()) { double total = 0; int count = 0; for (const auto& student : db.students()) { auto grade = student.getGrades().find(course.getCode()); if (grade != student.getGrades().end()) { total += grade->second; ++count; } } std::cout << "  " << course.getCode() << ": " << (count ? std::to_string(total / count) : "N/A (no grades)") << '\n'; }
    auto ranked = allStudents(db); ranked.erase(std::remove_if(ranked.begin(), ranked.end(), [](const Student* s) { return s->averageGrade() < 0; }), ranked.end()); std::sort(ranked.begin(), ranked.end(), [](const Student* a, const Student* b) { return a->averageGrade() > b->averageGrade(); }); std::cout << "\nTop-performing students:\n"; if (ranked.empty()) std::cout << "  No grades have been recorded.\n"; else { const std::size_t limit = std::min<std::size_t>(5, ranked.size()); for (std::size_t i = 0; i < limit; ++i) std::cout << "  " << i + 1 << ". " << ranked[i]->getName() << " (ID " << ranked[i]->getId() << "): " << std::fixed << std::setprecision(2) << ranked[i]->averageGrade() << '\n'; }
}
}

int main() {
    try {
        Database database; Auth auth;
        std::cout << "Student Management System\nFirst-run login: username admin, password admin123. Change it immediately.\n";
        while (!auth.login()) {}
        for (;;) { std::cout << "\n=== Main Menu ===\n1. Student management\n2. Course management\n3. Enrollment and grades\n4. Reports\n5. Change admin password\n0. Exit\n"; try { int choice = Utils::readInt("Choice: ", 0, 5); if (choice == 0) { std::cout << "Goodbye.\n"; return 0; } if (choice == 1) studentMenu(database); else if (choice == 2) courseMenu(database); else if (choice == 3) enrollmentMenu(database); else if (choice == 4) { reports(database); Utils::pause(); } else { auth.changePassword(); std::cout << "Password changed successfully.\n"; Utils::pause(); } } catch (const std::exception& error) { std::cout << "Error: " << error.what() << '\n'; Utils::pause(); } }
    } catch (const std::exception& error) { std::cerr << "Fatal startup/data error: " << error.what() << "\nFix or restore the affected data file, then restart.\n"; return 1; }
}
