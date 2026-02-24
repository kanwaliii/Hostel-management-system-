#include <iostream>
#include <string>
#include <cstdlib>
#include <fstream>   // FILE HANDLING
using namespace std;

// ================= GLOBAL DATA & STRUCTURES =================
string adminUser = "admin";
string adminPass = "1234";

struct Student {
    int id;
    string name;
    int roomNo;
};

Student students[50];
int totalStudents = 0;

int totalRooms = 20;
bool roomAvailable[20] = {true, true, true, true, true, true, true, true, true, true,true, true, true, true, true, true, true, true, true, true};

string complaints[30];
int totalComplaints = 0;

// ================= FILE HANDLING FUNCTIONS =================
void saveStudentsToFile() {
    ofstream file("students.txt",ios::trunc);
    for (int i = 0; i < totalStudents; i++) {
        file << students[i].id << " "
             << students[i].name << " "
             << students[i].roomNo << endl;
    }
    file.close();
}

void loadStudentsFromFile() {
    ifstream file("students.txt");
    while (file >> students[totalStudents].id
                >> students[totalStudents].name
                >> students[totalStudents].roomNo) {

        if (students[totalStudents].roomNo != -1)
            roomAvailable[students[totalStudents].roomNo - 1] = false;

        totalStudents++;
    }
    file.close();
}

void saveComplaintsToFile() {
    ofstream file("complaints.txt");
    for (int i = 0; i < totalComplaints; i++)
        file << complaints[i] << endl;
    file.close();
}

void loadComplaintsFromFile() {
    ifstream file("complaints.txt");
    while (getline(file, complaints[totalComplaints])) {
        totalComplaints++;
    }
    file.close();
}

// ================= FUNCTION DEFINITIONS =================
bool isIDExist(int id) {
    for (int i = 0; i < totalStudents; i++) {
        if (students[i].id == id)
            return true;
    }
    return false;
}
void roomAvailability() {
    system("cls");
    system("color 0F");
    for (int i = 0; i < totalRooms; i++) {
        cout << "Room " << i + 1 << ": ";
        if (roomAvailable[i]) cout << "Available\n";
        else cout << "Booked\n";
    }
    system("pause");
}

void bookRoom(int index) {
     system("cls");
    system("color 0E");
    int r;
    cout << "Enter Room Number (1-20): ";
    cin >> r;

    if (r >= 1 && r <= 20) {
        if (roomAvailable[r - 1]) {
            students[index].roomNo = r;
            roomAvailable[r - 1] = false;
            saveStudentsToFile();   // FILE SAVE
            system("color 0A");
            cout << "Room Booked Successfully!\n";
        } else {
            system("color 0C");
            cout << "Room already booked!\n";
        }
    } else {
        cout << "Invalid Room Number!\n";
    }
    system("pause");
}

void messInfo() {
    cout << "Mess Timing: 8AM–9PM | Fee: Rs.3000/month\n";
}

void securityInfo() {
    cout << "24/7 Guards | CCTV | Biometric Entry\n";
}

void medicalInfo() {
    cout << "Doctor Twice a Week | Emergency Support\n";
}

void feeCleanerInfo() {
    cout << "Hostel Fee: Rs.12000/Semester | Daily Cleaning\n";
}

void submitComplaint() {
    system("cls");
    system("color 0B");
    cout << "Enter Complaint: ";
    cin.ignore();
    getline(cin, complaints[totalComplaints]);
    totalComplaints++;
    saveComplaintsToFile();   // FILE SAVE
    system("color 0A");
    cout << "Complaint Submitted!\n";
    system("pause");
}

void viewComplaints() {
    system("cls");
    system("color 0D");
    cout << "\n===== COMPLAINTS =====\n";
    for (int i = 0; i < totalComplaints; i++)
        cout << i + 1 << ". " << complaints[i] << endl;
    system("pause");
}

void addStudent() {
    system("cls");
    system("color E0");
    int newID;
cout << "\nStudent ID: ";
cin >> newID;

if (isIDExist(newID)) {
    system("color 0C");
    cout << "This ID already exists!\n";
    system("pause");
    return;
}

students[totalStudents].id = newID;
   
    cout << "Student Name: ";
    cin.ignore();
    getline(cin, students[totalStudents].name);
    students[totalStudents].roomNo = -1;
    totalStudents++;
    saveStudentsToFile();   // FILE SAVE
    system("color 0A");
    cout << "Student Added Successfully!\n";
    system("pause");
}

void viewStudents() {
    system("cls");
    system("color 0F");
    cout << "\n===== STUDENT LIST =====\n";
    for (int i = 0; i < totalStudents; i++) {
        cout << "ID: " << students[i].id << " | Name: " << students[i].name << " | Room: ";
        if (students[i].roomNo == -1) cout << "Not Booked\n";
        else cout << students[i].roomNo << endl;
    }
    system("pause");
}

void deleteStudent() {
    system("cls");
    system("color 0C");
    int id;
    bool found = false;
    cout << "\n===== DELETE STUDENT =====\n";
    cout << "Enter Student ID to delete: ";
    cin >> id;

    for (int i = 0; i < totalStudents; i++) {
        if (students[i].id == id) {
            if (students[i].roomNo != -1)
                roomAvailable[students[i].roomNo - 1] = true;

            for (int j = i; j < totalStudents - 1; j++)
                students[j] = students[j + 1];

            totalStudents--;
            saveStudentsToFile();   // FILE SAVE
            found = true;
            cout << "Student deleted successfully!\n";
            break;
        }
    }
    if (!found) cout << "Student ID not found.\n";
    system("pause");
}

void studentPanel(int index) {
    int choice;
    do {
        system("cls");
        system("color 3F");
        cout << "\n===== STUDENT PANEL =====\n";
        cout << "Welcome " << students[index].name << endl;
        cout << "1. Room Availability\n2. Book Room\n3. Mess Info\n4. Security Info\n5. Medical Info\n6. Fee & Cleaner Info\n7. Submit Complaint\n8. Exit Student Panel\nChoice: ";
        cin >> choice;

        switch (choice) {
            case 1: roomAvailability(); break;
            case 2: bookRoom(index); break;
            case 3: messInfo(); system("pause"); break;
            case 4: securityInfo(); system("pause"); break;
            case 5: medicalInfo(); system("pause"); break;
            case 6: feeCleanerInfo(); system("pause"); break;
            case 7: submitComplaint(); break;
            case 8: cout << "Exiting Panel...\n"; break;
            default: cout << "Invalid option!\n"; system("pause");
        }
    } while (choice != 8);
}

void studentLogin() {
    system("cls");
    system("color 0E");
    int id;
    cout << "\nEnter Student ID: ";
    cin >> id;
    for (int i = 0; i < totalStudents; i++) {
        if (students[i].id == id) {
            studentPanel(i);
            return;
        }
    }
    cout << "Student not found!\n";
    system("pause");
}

void adminPanel() {
    int choice;
    do {
        system("cls");
        system("color 2F");
        cout << "\n===== ADMIN PANEL =====\n1. Add Student\n2. View Students\n3. Delete Student\n4. Room Availability\n5. View Complaints\n6. Exit Admin Panel\nChoice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: deleteStudent(); break;
            case 4: roomAvailability(); break;
            case 5: viewComplaints(); break;
            case 6: break;
            default: cout << "Invalid option!\n"; system("pause");
        }
    } while (choice != 6);
}

void adminLogin() {
    system("cls");
    system("color 60");
    string u, p;
    cout << "\n===== ADMIN LOGIN =====\nAdmin Username: "; cin >> u;
    cout << "Admin Password: "; cin >> p;

    if (u == adminUser && p == adminPass) adminPanel();
    else { cout << "Wrong credentials!\n"; system("pause"); }
}

void mainMenu() {
    int choice;
    do {
        system("cls");
        system("color 3F");
        cout << "\n===== HOSTEL MANAGEMENT SYSTEM =====\n1. Admin Panel\n2. Student Panel\n3. Exit\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: adminLogin(); break;
            case 2: studentLogin(); break;
            case 3: cout << "System Closed.\n"; break;
            default: cout << "Invalid choice!\n"; system("pause");
        }
    } while (choice != 3);
}

// ================= MAIN BODY =================
int main() {
    system("color 1F");

    loadStudentsFromFile();     // FILE LOAD
    loadComplaintsFromFile();  // FILE LOAD

    mainMenu();
    return 0;
}
