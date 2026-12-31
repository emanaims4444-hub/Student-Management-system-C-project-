# Student Management System (C++)

A beginner-friendly, console-based university semester project built with C++17.

## Features
- Add a student (roll number, name, department, semester, marks)
- View all student records
- Search a student by roll number
- Update student details
- Delete a student record with confirmation
- Calculate class average, pass count, and fail count
- Automatically save records in `students.txt` and load them when the program starts
- Input validation and duplicate roll-number prevention

## Concepts demonstrated
- **OOP:** `Student` and `StudentManagementSystem` classes, encapsulation, constructors, and member functions
- **File handling:** `ifstream` and `ofstream` for persistent records
- **Data structures:** `vector<Student>` for storing records
- **Searching:** linear search by roll number
- **Functions:** separate functions for each menu operation

## Requirements
- A C++ compiler supporting C++17 (GCC, Clang, or MinGW)

## Compile and run

### Windows (MinGW g++)
Open Command Prompt or terminal in this folder:

```bash
g++ -std=c++17 -Wall -Wextra -o StudentManagementSystem.exe main.cpp
StudentManagementSystem.exe
```

### Linux / macOS

```bash
g++ -std=c++17 -Wall -Wextra -o student_management main.cpp
./student_management
```

The `students.txt` file is created automatically in the program's current working directory after the first successful add operation. Keep it in the same folder when moving the project if you want to retain saved records.

## Grade criteria
| Marks | Grade |
|---:|:---:|
| 80–100 | A |
| 70–79 | B |
| 60–69 | C |
| 50–59 | D |
| 0–49 | F |

## Suggested test
1. Add roll number `101`, name `Sara Khan`, department `Software Engineering`, semester `5`, marks `86`.
2. View all students and confirm grade `A`.
3. Search roll number `101`.
4. Update the marks to `45` and verify grade `F`.
5. Check class statistics.
6. Delete roll number `101`.
7. Restart the program to confirm that saved records persist.

## Project structure
```
StudentManagementSystem/
├── main.cpp
└── README.md
```
