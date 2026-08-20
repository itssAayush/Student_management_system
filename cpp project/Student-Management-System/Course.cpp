#include "Course.h"
#include "Utils.h"

#include <stdexcept>

Course::Course(std::string code, std::string name, int creditHours, std::string instructor) : code_(std::move(code)), name_(std::move(name)), creditHours_(creditHours), instructor_(std::move(instructor)) {
    if (!Utils::isValidCourseCode(code_) || name_.empty() || instructor_.empty() || creditHours_ < 1 || creditHours_ > 12) throw std::invalid_argument("Invalid course record.");
}
const std::string& Course::getCode() const { return code_; } const std::string& Course::getName() const { return name_; } int Course::getCreditHours() const { return creditHours_; } const std::string& Course::getInstructor() const { return instructor_; }
void Course::setName(const std::string& name) { if (name.empty()) throw std::invalid_argument("Course name cannot be empty."); name_ = name; }
void Course::setCreditHours(int creditHours) { if (creditHours < 1 || creditHours > 12) throw std::out_of_range("Credit hours must be 1 to 12."); creditHours_ = creditHours; }
void Course::setInstructor(const std::string& instructor) { if (instructor.empty()) throw std::invalid_argument("Instructor cannot be empty."); instructor_ = instructor; }
std::string Course::serialize() const { return code_ + "|" + Utils::escapeField(name_) + "|" + std::to_string(creditHours_) + "|" + Utils::escapeField(instructor_); }
Course Course::deserialize(const std::string& line) { auto fields = Utils::splitEscaped(line, '|'); if (fields.size() != 4) throw std::runtime_error("Corrupted course record."); try { std::size_t used = 0; int credits = std::stoi(fields[2], &used); if (used != fields[2].size()) throw std::runtime_error("bad"); return Course(fields[0], fields[1], credits, fields[3]); } catch (const std::invalid_argument&) { throw std::runtime_error("Corrupted course record."); } }
