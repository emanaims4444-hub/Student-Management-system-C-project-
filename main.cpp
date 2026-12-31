#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <sstream>

using namespace std;

class Student {
private:
    int rollNo{};
    string name;
    string department;
    int semester{};
    float marks{};

public:
    Student() = default;
    Student(int roll, string studentName, string dept, int sem, float obtainedMarks)
        : rollNo(roll), name(std::move(studentName)), department(std::move(dept)), semester(sem), marks(obtainedMarks) {}

    int getRollNo() const { return rollNo; }
    string getName() const { return name; }
    string getDepartment() const { return department; }
    int getSemester() const { return semester; }
    float getMarks() const { return marks; }

    string getGrade() const {
        if (marks >= 80) return "A";
        if (marks >= 70) return "B";
        if (marks >= 60) return "C";
        if (marks >= 50) return "D";
        return "F";
    }

    void updateDetails(const string& newName, const string& newDepartment, int newSemester, float newMarks) {
        name = newName;
        department = newDepartment;
        semester = newSemester;
        marks = newMarks;
    }

    void display() const {
        cout << left << setw(10) << rollNo << setw(24) << name.substr(0, 22)
             << setw(18) << department.substr(0, 16) << setw(12) << semester
             << setw(12) << fixed << setprecision(1) << marks << getGrade() << '\n';
    }

    string toFileLine() const {
        // The delimiter is |; input validation prevents it from appearing in text fields.
        return to_string(rollNo) + "|" + name + "|" + department + "|" + to_string(semester) + "|" + to_string(marks);
    }
};

class StudentManagementSystem {
private:
    vector<Student> students;
    const string fileName = "students.txt";

    int findIndex(int rollNo) const {
        for (size_t i = 0; i < students.size(); ++i)
            if (students[i].getRollNo() == rollNo) return static_cast<int>(i);
        return -1;
    }

    static int readInt(const string& prompt, int minimum, int maximum) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value && value >= minimum && value <= maximum) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cout << "Invalid input. Enter a number between " << minimum << " and " << maximum << ".\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    static float readMarks() {
        float value;
        while (true) {
            cout << "Enter marks (0-100): ";
            if (cin >> value && value >= 0 && value <= 100) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cout << "Invalid marks. Please enter a value from 0 to 100.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    static string readText(const string& prompt) {
        string value;
        while (true) {
            cout << prompt;
            getline(cin, value);
            if (!value.empty() && value.find('|') == string::npos) return value;
            cout << "Input cannot be empty or contain the | character. Try again.\n";
        }
    }

    void saveToFile() const {
        ofstream out(fileName);
        if (!out) {
            cout << "Error: could not save student records.\n";
            return;
        }
        for (const auto& student : students) out << student.toFileLine() << '\n';
    }

    void loadFromFile() {
        ifstream in(fileName);
        if (!in) return; // First run: file will be created when a record is saved.
        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string rollText, name, department, semesterText, marksText;
            if (!getline(ss, rollText, '|') || !getline(ss, name, '|') ||
                !getline(ss, department, '|') || !getline(ss, semesterText, '|') ||
                !getline(ss, marksText)) continue;
            try {
                int roll = stoi(rollText);
                int semester = stoi(semesterText);
                float marks = stof(marksText);
                if (roll > 0 && semester >= 1 && semester <= 12 && marks >= 0 && marks <= 100 && findIndex(roll) == -1)
                    students.emplace_back(roll, name, department, semester, marks);
            } catch (...) {
                // Ignore a damaged or manually edited line and continue loading other records.
            }
        }
    }

    void printTableHeader() const {
        cout << '\n' << left << setw(10) << "Roll No" << setw(24) << "Name"
             << setw(18) << "Department" << setw(12) << "Semester" << setw(12) << "Marks" << "Grade\n";
        cout << string(82, '-') << '\n';
    }

public:
    StudentManagementSystem() { loadFromFile(); }

    void addStudent() {
        cout << "\n--- Add New Student ---\n";
        int roll = readInt("Enter roll number: ", 1, 999999);
        if (findIndex(roll) != -1) {
            cout << "A student with this roll number already exists.\n";
            return;
        }
        string name = readText("Enter student name: ");
        string department = readText("Enter department: ");
        int semester = readInt("Enter semester (1-10): ", 1, 10);
        float marks = readMarks();
        students.emplace_back(roll, name, department, semester, marks);
        saveToFile();
        cout << "Student added successfully.\n";
    }

    void viewAllStudents() const {
        cout << "\n--- All Student Records ---\n";
        if (students.empty()) { cout << "No student records found.\n"; return; }
        printTableHeader();
        for (const auto& student : students) student.display();
        cout << "\nTotal students: " << students.size() << '\n';
    }

    void searchStudent() const {
        cout << "\n--- Search Student ---\n";
        int roll = readInt("Enter roll number to search: ", 1, 999999);
        int index = findIndex(roll);
        if (index == -1) { cout << "Student not found.\n"; return; }
        printTableHeader();
        students[index].display();
    }

    void updateStudent() {
        cout << "\n--- Update Student ---\n";
        int roll = readInt("Enter roll number to update: ", 1, 999999);
        int index = findIndex(roll);
        if (index == -1) { cout << "Student not found.\n"; return; }
        cout << "Enter the updated details.\n";
        string name = readText("New name: ");
        string department = readText("New department: ");
        int semester = readInt("New semester (1-12): ", 1, 12);
        float marks = readMarks();
        students[index].updateDetails(name, department, semester, marks);
        saveToFile();
        cout << "Student record updated successfully.\n";
    }

    void deleteStudent() {
        cout << "\n--- Delete Student ---\n";
        int roll = readInt("Enter roll number to delete: ", 1, 999999);
        int index = findIndex(roll);
        if (index == -1) { cout << "Student not found.\n"; return; }
        cout << "Delete record for " << students[index].getName() << "? (y/n): ";
        char choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice == 'y' || choice == 'Y') {
            students.erase(students.begin() + index);
            saveToFile();
            cout << "Student deleted successfully.\n";
        } else cout << "Delete cancelled.\n";
    }

    void showStatistics() const {
        cout << "\n--- Class Statistics ---\n";
        if (students.empty()) { cout << "No records available for statistics.\n"; return; }
        float total = 0;
        int passed = 0;
        for (const auto& student : students) {
            total += student.getMarks();
            if (student.getMarks() >= 50) ++passed;
        }
        cout << "Total students : " << students.size() << '\n'
             << "Average marks  : " << fixed << setprecision(2) << total / students.size() << '\n'
             << "Passed         : " << passed << '\n'
             << "Failed         : " << students.size() - passed << '\n';
    }

    void run() {
        int choice;
        do {
            cout << "\n========================================\n"
                 << "       STUDENT MANAGEMENT SYSTEM\n"
                 << "========================================\n"
                 << "1. Add Student\n"
                 << "2. View All Students\n"
                 << "3. Search Student\n"
                 << "4. Update Student\n"
                 << "5. Delete Student\n"
                 << "6. Class Statistics\n"
                 << "0. Exit\n"
                 << "----------------------------------------\n";
            choice = readInt("Enter your choice: ", 0, 6);
            switch (choice) {
                case 1: addStudent(); break;
                case 2: viewAllStudents(); break;
                case 3: searchStudent(); break;
                case 4: updateStudent(); break;
                case 5: deleteStudent(); break;
                case 6: showStatistics(); break;
                case 0: cout << "Thank you for using Student Management System!\n"; break;
            }
        } while (choice != 0);
    }
};

int main() {
    StudentManagementSystem system;
    system.run();
    return 0;
}
