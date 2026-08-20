# Student Management System

A C++17, standard-library-only console application with file-backed persistence. On first run it creates `data/students.txt`, `data/courses.txt`, `data/enrollments.txt`, and `data/admin.txt`.

Default first-run administrator credentials are `admin` / `admin123`. Change the password immediately from the main menu.

The password hash is an educational salted FNV-style hash, not a cryptographically secure password-storage scheme. Real applications should use a dedicated password-hashing algorithm such as Argon2 or bcrypt.

## Build and run

Linux/macOS (with GCC or Clang):

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 main.cpp Student.cpp Course.cpp Enrollment.cpp Database.cpp Auth.cpp Utils.cpp -o student_management
./student_management
```

Windows (MinGW-w64):

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 main.cpp Student.cpp Course.cpp Enrollment.cpp Database.cpp Auth.cpp Utils.cpp -o student_management.exe
.\student_management.exe
```

Or, where GNU Make is available:

```sh
make
./student_management
```
