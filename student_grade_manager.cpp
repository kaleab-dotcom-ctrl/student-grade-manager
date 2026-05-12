/*
 * ============================================
 *   Student Grade Management System
 *   Author: Kaleab
 *   Description: A console-based C++ application
 *   to manage student records, grades, and GPA.
 * ============================================
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// ---- Data Structure ----
struct Student {
    int id;
    string name;
    float math;
    float english;
    float science;
    float average;
    string grade;
};

// ---- Function Prototypes ----
void addStudent(vector<Student>& students);
void viewAllStudents(const vector<Student>& students);
void searchStudent(const vector<Student>& students);
void deleteStudent(vector<Student>& students);
void saveToFile(const vector<Student>& students);
void loadFromFile(vector<Student>& students);
float calcAverage(float m, float e, float s);
string calcGrade(float avg);
void printHeader();
void printDivider();

// ---- Main ----
int main() {
    vector<Student> students;
    loadFromFile(students);

    int choice;

    do {
        printHeader();
        cout << "  [1] Add Student\n";
        cout << "  [2] View All Students\n";
        cout << "  [3] Search Student\n";
        cout << "  [4] Delete Student\n";
        cout << "  [5] Save & Exit\n";
        printDivider();
        cout << "  Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: addStudent(students); break;
            case 2: viewAllStudents(students); break;
            case 3: searchStudent(students); break;
            case 4: deleteStudent(students); break;
            case 5:
                saveToFile(students);
                cout << "\n  Data saved. Goodbye!\n\n";
                break;
            default:
                cout << "\n  Invalid choice. Try again.\n";
        }

    } while (choice != 5);

    return 0;
}

// ---- Add Student ----
void addStudent(vector<Student>& students) {
    Student s;
    printDivider();
    cout << "\n  -- Add New Student --\n\n";

    s.id = students.size() + 1;

    cout << "  Full Name: ";
    getline(cin, s.name);

    cout << "  Math Score (0-100): ";
    cin >> s.math;

    cout << "  English Score (0-100): ";
    cin >> s.english;

    cout << "  Science Score (0-100): ";
    cin >> s.science;
    cin.ignore();

    s.average = calcAverage(s.math, s.english, s.science);
    s.grade = calcGrade(s.average);

    students.push_back(s);

    cout << "\n  Student added! Average: " << fixed << setprecision(2)
         << s.average << " | Grade: " << s.grade << "\n";
    printDivider();
}

// ---- View All Students ----
void viewAllStudents(const vector<Student>& students) {
    printDivider();
    if (students.empty()) {
        cout << "\n  No students found.\n";
        return;
    }

    cout << "\n  " << left
         << setw(5)  << "ID"
         << setw(20) << "Name"
         << setw(8)  << "Math"
         << setw(10) << "English"
         << setw(10) << "Science"
         << setw(10) << "Average"
         << setw(6)  << "Grade" << "\n";
    printDivider();

    for (const auto& s : students) {
        cout << "  " << left
             << setw(5)  << s.id
             << setw(20) << s.name
             << setw(8)  << s.math
             << setw(10) << s.english
             << setw(10) << s.science
             << setw(10) << fixed << setprecision(2) << s.average
             << setw(6)  << s.grade << "\n";
    }
    printDivider();
}

// ---- Search Student ----
void searchStudent(const vector<Student>& students) {
    printDivider();
    cout << "\n  Enter student name to search: ";
    string name;
    getline(cin, name);

    bool found = false;
    for (const auto& s : students) {
        if (s.name.find(name) != string::npos) {
            cout << "\n  Found: " << s.name
                 << " | Average: " << fixed << setprecision(2) << s.average
                 << " | Grade: " << s.grade << "\n";
            found = true;
        }
    }

    if (!found) cout << "\n  No student found with that name.\n";
    printDivider();
}

// ---- Delete Student ----
void deleteStudent(vector<Student>& students) {
    printDivider();
    cout << "\n  Enter student ID to delete: ";
    int id;
    cin >> id;
    cin.ignore();

    for (auto it = students.begin(); it != students.end(); ++it) {
        if (it->id == id) {
            cout << "\n  Deleted: " << it->name << "\n";
            students.erase(it);
            return;
        }
    }
    cout << "\n  Student with ID " << id << " not found.\n";
    printDivider();
}

// ---- Save to File ----
void saveToFile(const vector<Student>& students) {
    ofstream file("students.txt");
    for (const auto& s : students) {
        file << s.id << "\n"
             << s.name << "\n"
             << s.math << "\n"
             << s.english << "\n"
             << s.science << "\n";
    }
    file.close();
}

// ---- Load from File ----
void loadFromFile(vector<Student>& students) {
    ifstream file("students.txt");
    if (!file.is_open()) return;

    Student s;
    while (file >> s.id) {
        file.ignore();
        getline(file, s.name);
        file >> s.math >> s.english >> s.science;
        file.ignore();
        s.average = calcAverage(s.math, s.english, s.science);
        s.grade = calcGrade(s.average);
        students.push_back(s);
    }
    file.close();
}

// ---- Calculate Average ----
float calcAverage(float m, float e, float s) {
    return (m + e + s) / 3.0f;
}

// ---- Calculate Grade ----
string calcGrade(float avg) {
    if (avg >= 90) return "A+";
    else if (avg >= 85) return "A";
    else if (avg >= 80) return "A-";
    else if (avg >= 75) return "B+";
    else if (avg >= 70) return "B";
    else if (avg >= 65) return "C+";
    else if (avg >= 60) return "C";
    else if (avg >= 50) return "D";
    else return "F";
}

// ---- UI Helpers ----
void printHeader() {
    cout << "\n";
    printDivider();
    cout << "    STUDENT GRADE MANAGEMENT SYSTEM\n";
    printDivider();
}

void printDivider() {
    cout << "  ----------------------------------------\n";
}
