#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

// ==========================================
// Base Classes and Entities
// ==========================================

class Course {
public:
    string courseID;
    string courseName;
    int credits;

    Course() : credits(0) {}
    Course(string id, string name, int c) : courseID(id), courseName(name), credits(c) {}
};

class Student {
public:
    string id;
    string password;
    string name;
    string department;
    int marks;
    int attendance;
    string feeStatus;

    Student() : marks(0), attendance(0) {}
    Student(string i, string pass, string n, string dept, int m, int att, string fee)
        : id(i), password(pass), name(n), department(dept), marks(m), attendance(att), feeStatus(fee) {}
    
    void displayProfile() const {
        cout << "\n--- Student Profile ---\n";
        cout << "ID: " << id << "\nName: " << name << "\nDepartment: " << department << endl;
    }
};

class Faculty {
public:
    string id;
    string password;
    string name;
    string department;

    Faculty() {}
    Faculty(string i, string pass, string n, string dept)
        : id(i), password(pass), name(n), department(dept) {}
    
    void displayProfile() const {
        cout << "\n--- Faculty Profile ---\n";
        cout << "ID: " << id << "\nName: " << name << "\nDepartment: " << department << endl;
    }
};

// ==========================================
// Supporting Modules (Attendance & Exam)
// ==========================================

class Attendance {
public:
    // Mark attendance for a specific student
    static void markAttendance(vector<Student>& students, const string& studentId) {
        bool found = false;
        for (auto& s : students) {
            if (s.id == studentId) {
                s.attendance += 1;
                cout << "Attendance marked successfully for " << s.name << ".\n";
                cout << "Total Classes Attended: " << s.attendance << endl;
                found = true;
                break;
            }
        }
        if (!found) cout << "Student ID not found!\n";
    }
};

class Exam {
public:
    // Add/Update marks for a specific student
    static void addMarks(vector<Student>& students, const string& studentId, int marksToAdd) {
        bool found = false;
        for (auto& s : students) {
            if (s.id == studentId) {
                s.marks = marksToAdd;
                cout << "Marks updated successfully for " << s.name << ".\n";
                found = true;
                break;
            }
        }
        if (!found) cout << "Student ID not found!\n";
    }
};

// ==========================================
// Main ERP System Controller
// ==========================================

class ERPSystemController {
private:
    vector<Student> students;
    vector<Faculty> faculties;
    vector<Course> courses;

    // File Handling
    void loadData() {
        // Load Students
        ifstream studentFile("students.txt");
        if (studentFile) {
            string id, pass, name, dept, fee;
            int marks, att;
            while (studentFile >> id >> pass >> name >> dept >> marks >> att >> fee) {
                students.push_back(Student(id, pass, name, dept, marks, att, fee));
            }
            studentFile.close();
        }

        // Load Faculties
        ifstream facultyFile("faculty.txt");
        if (facultyFile) {
            string id, pass, name, dept;
            while (facultyFile >> id >> pass >> name >> dept) {
                faculties.push_back(Faculty(id, pass, name, dept));
            }
            facultyFile.close();
        }

        // Load Courses
        ifstream courseFile("courses.txt");
        if (courseFile) {
            string id, name;
            int credits;
            while (courseFile >> id >> name >> credits) {
                courses.push_back(Course(id, name, credits));
            }
            courseFile.close();
        }
    }

    void saveData() const {
        // Save Students
        ofstream studentFile("students.txt");
        for (const auto& s : students) {
            studentFile << s.id << " " << s.password << " " << s.name << " " 
                        << s.department << " " << s.marks << " " << s.attendance << " " << s.feeStatus << "\n";
        }
        studentFile.close();

        // Save Faculties
        ofstream facultyFile("faculty.txt");
        for (const auto& f : faculties) {
            facultyFile << f.id << " " << f.password << " " << f.name << " " << f.department << "\n";
        }
        facultyFile.close();

        // Save Courses
        ofstream courseFile("courses.txt");
        for (const auto& c : courses) {
            courseFile << c.courseID << " " << c.courseName << " " << c.credits << "\n";
        }
        courseFile.close();
    }

    // Role-Based Menus
    void adminMenu() {
        int choice;
        while (true) {
            cout << "\n========== ADMIN DASHBOARD ==========\n";
            cout << "1. Add Student\n";
            cout << "2. View All Students\n";
            cout << "3. Add Faculty\n";
            cout << "4. View All Faculties\n";
            cout << "5. Manage Courses (Add Course)\n";
            cout << "6. Logout\n";
            cout << "Enter your choice: ";
            cin >> choice;

            if (choice == 1) {
                string id, pass, name, dept, fee;
                cout << "Enter Student ID: "; cin >> id;
                cout << "Enter Password: "; cin >> pass;
                cout << "Enter Name (No_Spaces): "; cin >> name;
                cout << "Enter Department: "; cin >> dept;
                cout << "Enter Fee Status (Paid/Unpaid): "; cin >> fee;
                students.push_back(Student(id, pass, name, dept, 0, 0, fee));
                cout << "Student added successfully!\n";
                saveData();
            }
            else if (choice == 2) {
                cout << "\n--- Student Records ---\n";
                cout << left << setw(10) << "ID" << setw(15) << "Name" << setw(15) << "Dept" 
                     << setw(10) << "Marks" << setw(15) << "Attendance" << "Fee Status" << endl;
                cout << "------------------------------------------------------------------------\n";
                for (const auto& s : students) {
                    cout << left << setw(10) << s.id << setw(15) << s.name << setw(15) << s.department 
                         << setw(10) << s.marks << setw(15) << s.attendance << s.feeStatus << endl;
                }
            }
            else if (choice == 3) {
                string id, pass, name, dept;
                cout << "Enter Faculty ID: "; cin >> id;
                cout << "Enter Password: "; cin >> pass;
                cout << "Enter Name (No_Spaces): "; cin >> name;
                cout << "Enter Department: "; cin >> dept;
                faculties.push_back(Faculty(id, pass, name, dept));
                cout << "Faculty added successfully!\n";
                saveData();
            }
            else if (choice == 4) {
                cout << "\n--- Faculty Records ---\n";
                cout << left << setw(10) << "ID" << setw(20) << "Name" << "Department" << endl;
                cout << "--------------------------------------------------\n";
                for (const auto& f : faculties) {
                    cout << left << setw(10) << f.id << setw(20) << f.name << f.department << endl;
                }
            }
            else if (choice == 5) {
                string id, name;
                int credits;
                cout << "Enter Course ID: "; cin >> id;
                cout << "Enter Course Name (No_Spaces): "; cin >> name;
                cout << "Enter Credits: "; cin >> credits;
                courses.push_back(Course(id, name, credits));
                cout << "Course added successfully!\n";
                saveData();
            }
            else if (choice == 6) {
                break;
            }
            else {
                cout << "Invalid choice! Try again.\n";
            }
        }
    }

    void facultyMenu(const Faculty& loggedInFaculty) {
        int choice;
        while (true) {
            cout << "\n========== FACULTY DASHBOARD ==========\n";
            cout << "Welcome, " << loggedInFaculty.name << " (" << loggedInFaculty.department << ")\n";
            cout << "1. View Student List\n";
            cout << "2. Mark Student Attendance\n";
            cout << "3. Add/Update Student Marks\n";
            cout << "4. Logout\n";
            cout << "Enter your choice: ";
            cin >> choice;

            if (choice == 1) {
                cout << "\n--- Student List ---\n";
                cout << left << setw(10) << "ID" << setw(20) << "Name" << "Department" << endl;
                cout << "--------------------------------------------------\n";
                for (const auto& s : students) {
                    cout << left << setw(10) << s.id << setw(20) << s.name << s.department << endl;
                }
            }
            else if (choice == 2) {
                string studentId;
                cout << "Enter Student ID to mark attendance: ";
                cin >> studentId;
                Attendance::markAttendance(students, studentId);
                saveData();
            }
            else if (choice == 3) {
                string studentId;
                int marks;
                cout << "Enter Student ID: ";
                cin >> studentId;
                cout << "Enter Marks: ";
                cin >> marks;
                Exam::addMarks(students, studentId, marks);
                saveData();
            }
            else if (choice == 4) {
                break;
            }
            else {
                cout << "Invalid choice! Try again.\n";
            }
        }
    }

    void studentMenu(const Student& loggedInStudent) {
        int choice;
        // Need to find the live object in vector to show updated values
        Student* currentObj = nullptr;
        for(auto& s : students) {
            if(s.id == loggedInStudent.id) {
                currentObj = &s;
                break;
            }
        }

        while (true) {
            cout << "\n========== STUDENT DASHBOARD ==========\n";
            cout << "Welcome, " << currentObj->name << "\n";
            cout << "1. View Profile\n";
            cout << "2. View Attendance\n";
            cout << "3. View Marks\n";
            cout << "4. View Fee Status\n";
            cout << "5. Logout\n";
            cout << "Enter your choice: ";
            cin >> choice;

            if (choice == 1) {
                currentObj->displayProfile();
            }
            else if (choice == 2) {
                cout << "\nTotal Classes Attended: " << currentObj->attendance << endl;
            }
            else if (choice == 3) {
                cout << "\nTotal Marks Obtained: " << currentObj->marks << endl;
            }
            else if (choice == 4) {
                cout << "\nFee Status: " << currentObj->feeStatus << endl;
            }
            else if (choice == 5) {
                break;
            }
            else {
                cout << "Invalid choice! Try again.\n";
            }
        }
    }

public:
    ERPSystemController() {
        loadData();
    }

    void startSystem() {
        int role;
        while (true) {
            cout << "\n============================================\n";
            cout << "       UNIVERSITY ERP SYSTEM (CONSOLE)      \n";
            cout << "============================================\n";
            cout << "Login as:\n";
            cout << "1. Admin\n";
            cout << "2. Faculty\n";
            cout << "3. Student\n";
            cout << "4. Exit Application\n";
            cout << "Enter choice: ";
            cin >> role;

            if (role == 1) {
                string id, pass;
                cout << "Enter Admin ID: "; cin >> id;
                cout << "Enter Password: "; cin >> pass;
                // Hardcoded admin for demonstration
                if (id == "admin" && pass == "admin123") {
                    cout << "Login Successful!\n";
                    adminMenu();
                } else {
                    cout << "Invalid Admin Credentials!\n";
                }
            }
            else if (role == 2) {
                string id, pass;
                cout << "Enter Faculty ID: "; cin >> id;
                cout << "Enter Password: "; cin >> pass;
                bool found = false;
                for (const auto& f : faculties) {
                    if (f.id == id && f.password == pass) {
                        cout << "Login Successful!\n";
                        facultyMenu(f);
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "Invalid Faculty Credentials!\n";
            }
            else if (role == 3) {
                string id, pass;
                cout << "Enter Student ID: "; cin >> id;
                cout << "Enter Password: "; cin >> pass;
                bool found = false;
                for (const auto& s : students) {
                    if (s.id == id && s.password == pass) {
                        cout << "Login Successful!\n";
                        studentMenu(s);
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "Invalid Student Credentials!\n";
            }
            else if (role == 4) {
                cout << "Exiting the ERP System. Goodbye!\n";
                break;
            }
            else {
                cout << "Invalid choice. Please select from 1-4.\n";
            }
        }
    }
};

// ==========================================
// Main Function
// ==========================================

int main() {
    // Create an instance of the system controller and start the application
    ERPSystemController erp;
    erp.startSystem();
    
    return 0;
}
