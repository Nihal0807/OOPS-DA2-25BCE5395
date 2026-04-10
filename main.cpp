#include <iostream>    // For input/output
#include <vector>      // For dynamic array (STL)
#include <fstream>     // For file handling
#include <sstream>     // For string parsing
using namespace std;

// ============================ STUDENT CLASS ================================
class Student {
private:
    // DATA MEMBERS
    int regNo;       // Unique register number
    string name;     // Student name
    int cat1, cat2, fat; // Marks
    float total;     // Total marks
    float average;   // Average marks
    char grade;      // Grade (A/B/C/F)

public:
    // CONSTRUCTORS
    // Default constructor
    Student() {
        regNo = 0; name = "";
        cat1 = cat2 = fat = 0;
        total = 0; average = 0; grade = 'F';
    }

    // Parameterized constructor
    Student(int r, string n, int c1, int c2, int f) {
        regNo = r; name = n;
        cat1 = c1; cat2 = c2; fat = f;
        computeResults(); // Automatically compute
    }

    // COMPUTATION FUNCTIONS
    void computeResults() {
        total = cat1 + cat2 + fat;
        average = total / 3.0;
        if (average >= 85)      grade = 'A';
        else if (average >= 70) grade = 'B';
        else if (average >= 50) grade = 'C';
        else                    grade = 'F';
    }

    // DISPLAY FUNCTION
    void display() {
        cout << "\n----------------------------------\n";
        cout << "RegNo   : " << regNo   << endl;
        cout << "Name    : " << name    << endl;
        cout << "CAT1    : " << cat1    << endl;
        cout << "CAT2    : " << cat2    << endl;
        cout << "FAT     : " << fat     << endl;
        cout << "Total   : " << total   << endl;
        cout << "Average : " << average << endl;
        cout << "Grade   : " << grade   << endl;
        cout << "----------------------------------\n";
    }

    // FILE CONVERSION
    string toFileString() {
        stringstream ss;
        ss << regNo << "," << name << "," << cat1 << "," << cat2 << "," << fat;
        return ss.str();
    }

    // GETTERS
    int  getRegNo() { return regNo; }
    float getTotal() { return total; }
    char getGrade() { return grade; }

    // UPDATE FUNCTION
    void updateMarks(int c1, int c2, int f) {
        cat1 = c1; cat2 = c2; fat = f;
        computeResults(); // Recalculate
    }
};

// ============================ STUDENT MANAGER ================================
class StudentManager {
private:
    vector<Student> students; // Vector to store students
    string filename;          // File name

public:
    // Constructor
    StudentManager() {
        filename = "students.txt"; // File initialization
    }

    // ================= FILE HANDLING =================
    void loadFromFile() {
        students.clear();
        ifstream file(filename);
        if (!file) { cout << "File not found, starting fresh...\n"; return; }
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string temp; int reg, c1, c2, f; string name;
            getline(ss, temp, ','); reg = stoi(temp);
            getline(ss, name, ',');
            getline(ss, temp, ','); c1 = stoi(temp);
            getline(ss, temp, ','); c2 = stoi(temp);
            getline(ss, temp, ','); f = stoi(temp);
            students.push_back(Student(reg, name, c1, c2, f));
        }
        file.close();
    }

    void saveToFile() {
        ofstream file(filename);
        for (int i = 0; i < students.size(); i++)
            file << students[i].toFileString() << endl;
        file.close();
    }

    // ================= VALIDATION =================
    bool isDuplicate(int reg) {
        for (int i = 0; i < students.size(); i++)
            if (students[i].getRegNo() == reg) return true;
        return false;
    }

    bool validMarks(int c1, int c2, int f) {
        if (c1 < 0 || c1 > 100) return false;
        if (c2 < 0 || c2 > 100) return false;
        if (f  < 0 || f  > 100) return false;
        return true;
    }

    // ================= CORE OPERATIONS =================
    void addStudent() {
        int reg, c1, c2, f; string name;
        cout << "Enter RegNo: "; cin >> reg;
        if (isDuplicate(reg)) { cout << "Duplicate RegNo not allowed!\n"; return; }
        cout << "Enter Name: "; cin >> name;
        cout << "Enter CAT1 CAT2 FAT: "; cin >> c1 >> c2 >> f;
        if (!validMarks(c1, c2, f)) { cout << "Invalid marks!\n"; return; }
        Student s(reg, name, c1, c2, f);
        students.push_back(s);
        saveToFile();
        cout << "Student added successfully!\n";
    }

    void searchStudent() {
        int reg; cout << "Enter RegNo: "; cin >> reg;
        for (int i = 0; i < students.size(); i++)
            if (students[i].getRegNo() == reg) { students[i].display(); return; }
        cout << "Student not found!\n";
    }

    void updateStudent() {
        int reg; cout << "Enter RegNo: "; cin >> reg;
        for (int i = 0; i < students.size(); i++) {
            if (students[i].getRegNo() == reg) {
                int c1, c2, f;
                cout << "Enter new CAT1 CAT2 FAT: "; cin >> c1 >> c2 >> f;
                if (!validMarks(c1, c2, f)) { cout << "Invalid marks!\n"; return; }
                students[i].updateMarks(c1, c2, f);
                saveToFile();
                cout << "Updated successfully!\n"; return;
            }
        }
        cout << "Student not found!\n";
    }

    void deleteStudent() {
        int reg; cout << "Enter RegNo: "; cin >> reg;
        for (int i = 0; i < students.size(); i++) {
            if (students[i].getRegNo() == reg) {
                char confirm;
                cout << "Confirm delete (y/n): "; cin >> confirm;
                if (confirm == 'y') {
                    students.erase(students.begin() + i);
                    saveToFile();
                    cout << "Deleted successfully!\n";
                }
                return;
            }
        }
        cout << "Student not found!\n";
    }

    // ================= REPORTS =================
    void showTopper() {
        if (students.size() == 0) { cout << "No data available!\n"; return; }
        float max = students[0].getTotal();
        for (int i = 1; i < students.size(); i++)
            if (students[i].getTotal() > max) max = students[i].getTotal();
        cout << "\nTopper(s):\n";
        for (int i = 0; i < students.size(); i++)
            if (students[i].getTotal() == max) students[i].display();
    }

    void classStats() {
        if (students.size() == 0) { cout << "No data available!\n"; return; }
        float max = students[0].getTotal(), min = students[0].getTotal(), sum = 0;
        for (int i = 0; i < students.size(); i++) {
            float t = students[i].getTotal();
            if (t > max) max = t; if (t < min) min = t; sum += t;
        }
        cout << "Highest Total: " << max << endl;
        cout << "Lowest Total : " << min << endl;
        cout << "Average Total: " << sum / students.size() << endl;
    }

    void gradeDistribution() {
        int A = 0, B = 0, C = 0, F = 0;
        for (int i = 0; i < students.size(); i++) {
            char g = students[i].getGrade();
            if (g == 'A') A++; else if (g == 'B') B++;
            else if (g == 'C') C++; else F++;
        }
        cout << "\nGrade Distribution:\n";
        cout << "A: " << A << "  B: " << B << "  C: " << C << "  Fail: " << F << endl;
    }
};

// ============================ MAIN FUNCTION ================================
int main() {
    StudentManager sm;
    sm.loadFromFile(); // Load data
    int choice;
    do {
        cout << "\n=========== MENU ===========\n";
        cout << "1. Add Student\n";
        cout << "2. Search Student\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Show Topper\n";
        cout << "6. Class Statistics\n";
        cout << "7. Grade Distribution\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: sm.addStudent();        break;

            case 2: sm.searchStudent();     break;

            case 3: sm.updateStudent();     break;

            case 4: sm.deleteStudent();     break;

            case 5: sm.showTopper();        break;
            case 6: sm.classStats();        break;
            case 7: sm.gradeDistribution(); break;
            case 8: cout << "Exiting program...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 8);
    return 0;
}