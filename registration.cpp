
#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <algorithm>
using namespace std;

const int SIZE = 10;

// Student Node for Linked List
struct Student {
    int rollNo;
    string name;
    string department;
    vector<string> courses;
    Student* next;
};

// Linked List and Hash Table
Student* head = nullptr;
vector<list<Student*>> hashTable(SIZE);

// Hash Function
int hashFunction(int rollNo) {
    return rollNo % SIZE;
}

// Search Student using Hash Table
Student* searchStudent(int rollNo) {
    int index = hashFunction(rollNo);

    for (Student* s : hashTable[index]) {
        if (s->rollNo == rollNo)
            return s;
    }

    return nullptr;
}

// Register New Student
void registerStudent() {
    Student* s = new Student;

    cout << "Enter Roll Number: ";
    cin >> s->rollNo;

    if (searchStudent(s->rollNo) != nullptr) {
        cout << "Roll Number already exists!\n";
        delete s;
        return;
    }

    cout << "Enter Student Name: ";
    cin >> ws;
    getline(cin, s->name);

    cout << "Enter Department: ";
    getline(cin, s->department);

    s->next = head;
    head = s;

    int index = hashFunction(s->rollNo);
    hashTable[index].push_back(s);

    cout << "Student registered successfully!\n";
}

// Update Student Information
void updateStudent() {
    int rollNo;

    cout << "Enter Roll Number: ";
    cin >> rollNo;

    Student* s = searchStudent(rollNo);

    if (s == nullptr) {
        cout << "Student not found!\n";
        return;
    }

    cout << "Enter New Name: ";
    cin >> ws;
    getline(cin, s->name);

    cout << "Enter New Department: ";
    getline(cin, s->department);

    cout << "Student information updated!\n";
}

// Enroll Student in Course
void enrollCourse() {
    int rollNo;
    string course;

    cout << "Enter Roll Number: ";
    cin >> rollNo;

    Student* s = searchStudent(rollNo);

    if (s == nullptr) {
        cout << "Student not found!\n";
        return;
    }

    cout << "Enter Course Name: ";
    cin >> ws;
    getline(cin, course);

    if (find(s->courses.begin(), s->courses.end(), course)
        != s->courses.end()) {
        cout << "Already enrolled in this course!\n";
        return;
    }

    s->courses.push_back(course);

    cout << "Course enrolled successfully!\n";
}

// Withdraw Student from Course
void withdrawCourse() {
    int rollNo;
    string course;

    cout << "Enter Roll Number: ";
    cin >> rollNo;

    Student* s = searchStudent(rollNo);

    if (s == nullptr) {
        cout << "Student not found!\n";
        return;
    }

    cout << "Enter Course Name to withdraw: ";
    cin >> ws;
    getline(cin, course);

    auto it = find(s->courses.begin(),
                   s->courses.end(), course);

    if (it != s->courses.end()) {
        s->courses.erase(it);
        cout << "Course withdrawn successfully!\n";
    } else {
        cout << "Course not found!\n";
    }
}

// Remove Student Record
void removeStudent() {
    int rollNo;

    cout << "Enter Roll Number to remove: ";
    cin >> rollNo;

    Student* s = searchStudent(rollNo);

    if (s == nullptr) {
        cout << "Student not found!\n";
        return;
    }

    // Remove from Linked List
    if (head == s) {
        head = s->next;
    } else {
        Student* temp = head;

        while (temp->next != s)
            temp = temp->next;

        temp->next = s->next;
    }

    // Remove from Hash Table
    int index = hashFunction(rollNo);
    hashTable[index].remove(s);

    delete s;

    cout << "Student record removed successfully!\n";
}

// Display All Students
void displayStudents() {
    Student* temp = head;

    if (temp == nullptr) {
        cout << "No student records available!\n";
        return;
    }

    cout << "\n--- Student Records ---\n";

    while (temp != nullptr) {
        cout << "\nRoll Number: " << temp->rollNo;
        cout << "\nName: " << temp->name;
        cout << "\nDepartment: " << temp->department;

        cout << "\nCourses Enrolled: ";

        if (temp->courses.empty()) {
            cout << "None";
        } else {
            for (string course : temp->courses) {
                cout << course << ", ";
            }
        }

        cout << "\n----------------------\n";

        temp = temp->next;
    }
}

// Main Function
int main() {
    int choice, rollNo;

    do {
        cout << "\n===== UNIVERSITY STUDENT SYSTEM =====";
        cout << "\n1. Register Student";
        cout << "\n2. Update Student";
        cout << "\n3. Enroll in Course";
        cout << "\n4. Withdraw from Course";
        cout << "\n5. Remove Student";
        cout << "\n6. Display Students";
        cout << "\n7. Search Student";
        cout << "\n8. Exit";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                registerStudent();
                break;

            case 2:
                updateStudent();
                break;

            case 3:
                enrollCourse();
                break;

            case 4:
                withdrawCourse();
                break;

            case 5:
                removeStudent();
                break;

            case 6:
                displayStudents();
                break;

            case 7:
                cout << "Enter Roll Number: ";
                cin >> rollNo;

                {
                    Student* s = searchStudent(rollNo);

                    if (s != nullptr) {
                        cout << "\nStudent Found!";
                        cout << "\nName: " << s->name;
                        cout << "\nDepartment: " << s->department;
                    } else {
                        cout << "Student not found!\n";
                    }
                }
                break;

            case 8:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 8);

    return 0;
}
