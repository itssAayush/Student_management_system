CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2
TARGET := student_management
SOURCES := main.cpp Student.cpp Course.cpp Enrollment.cpp Database.cpp Auth.cpp Utils.cpp

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	$(RM) $(TARGET) $(TARGET).exe
