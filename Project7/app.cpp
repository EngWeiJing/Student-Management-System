#define _CRT_SECURE_NO_WARNINGS
#include	<iostream>
#include    <sstream>
#include    <string>
#include	<fstream>
#include	<cstdlib>
#include	<cstdio>
#include	<ctime>
#include	"BST.h"
#include    "Student.h"

using namespace std;

bool readFile(const char*, BST*);

//Read student records from file and insert into BST
bool readFile(const char* filename, BST* t1) {
    ifstream inFile(filename);
    if (!inFile.is_open()) {
        cout << "Error: Cannot open file " << filename << endl;
        return false;
    }

    Student s;
    string line;
    int count = 0;

    while (getline(inFile, line)) {
        if (line.find("Student Id") != string::npos) {
            // ---- Student Id ----
            string idStr = line.substr(line.find("=") + 1);
            s.id = stoi(idStr);

            // ---- Name ----
            getline(inFile, line);
            string nameStr = line.substr(line.find("=") + 1);
            nameStr.erase(0, nameStr.find_first_not_of(" \t"));
            strncpy(s.name, nameStr.c_str(), sizeof(s.name));
            s.name[sizeof(s.name) - 1] = '\0';

            // ---- Address ----
            getline(inFile, line);
            string addrStr = line.substr(line.find("=") + 1);
            addrStr.erase(0, addrStr.find_first_not_of(" \t"));
            strncpy(s.address, addrStr.c_str(), sizeof(s.address));
            s.address[sizeof(s.address) - 1] = '\0';

            // ---- DOB ----
            getline(inFile, line);
            string dobStr = line.substr(line.find("=") + 1);
            dobStr.erase(0, dobStr.find_first_not_of(" \t"));
            strncpy(s.DOB, dobStr.c_str(), sizeof(s.DOB));
            s.DOB[sizeof(s.DOB) - 1] = '\0';

            // ---- Phone ----
            getline(inFile, line);
            string phoneStr = line.substr(line.find("=") + 1);
            phoneStr.erase(0, phoneStr.find_first_not_of(" \t"));
            strncpy(s.phone_no, phoneStr.c_str(), sizeof(s.phone_no));
            s.phone_no[sizeof(s.phone_no) - 1] = '\0';

            // ---- Course ----
            getline(inFile, line);
            string courseStr = line.substr(line.find("=") + 1);
            courseStr.erase(0, courseStr.find_first_not_of(" \t"));
            strncpy(s.course, courseStr.c_str(), sizeof(s.course));
            s.course[sizeof(s.course) - 1] = '\0';

            // ---- CGPA ----
            getline(inFile, line);
            string cgpaStr = line.substr(line.find("=") + 1);
            s.cgpa = stod(cgpaStr);

            // insert BST
            t1->insert(s);
            count++;
        }
    }

    cout << count << " student record(s) successfully read." << endl;
    inFile.close();
    return true;
}









int main() {
    BST t1;   
    BST t2;   

    int choice;
    do {
        cout << "\n===== MENU =====" << endl;
        cout << "1. Read data to BST" << endl;
        cout << "2. Print deepest nodes" << endl;
        cout << "3. Display Student" << endl;
        cout << "4. Clone subtree" << endl;
        cout << "5. Print Level Nodes"<<endl;
        cout << "6. Print all external paths" << endl;
        cout << "7. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            if (readFile("student.txt", &t1)) {
                cout << "File read successfully." << endl;
            }
            else {
                cout << "File read failed." << endl;
            }
            break;
        }
        case 2: {
            cout << "Deepest nodes: " << endl;
            if (!t1.deepestNodes()) {
                cout << "Tree is empty." << endl;
            }
            break;
        }

        case 3: {
            if (t1.empty()) {
                cout << "Tree is empty. Load data first." << endl;
                break;
            }

            int order, source;
            cout << "Enter order (1 = ascending, 2 = descending): ";
            cin >> order;
            cout << "Enter source (1 = screen, 2 = file): ";
            cin >> source;

            if (!t1.display(order, source)) {
                cout << "Display failed (empty tree or file error)." << endl;
            }
            else {
                if (source == 1) {
                    cout << "\nStudents printed to screen." << endl;
                }
                else {
                    cout << "\nStudents written to student-info.txt" << endl;
                }
            }
            break;
        }

        case 4: {
            if (!t1.empty()) {
                if (!t2.empty()) {
                    cout << "Subtree clone BST (t2) is not empty. Clearing it before cloning." << endl;
                   
                    t2.~BST();  
                    new(&t2) BST(); 
                }

                int idToClone;
                cout << "Enter Student ID to clone subtree from: ";
                while (!(cin >> idToClone)) {
                    cin.clear(); 
                    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
                    cout << "Invalid input. Please enter a valid numeric Student ID: ";
                }

                Student temp;
                temp.id = idToClone;

                bool result = t2.CloneSubtree(t1, temp);

                if (result) {
                    cout << "\nOriginal tree (t1) - Preorder print:\n";
                    t1.preOrderPrint();

                    cout << "\nCloned subtree (t2) - Preorder print:\n";
                    t2.preOrderPrint();
                }
                else {
                    cout << "Cannot clone subtree." << endl;
                }
            }
            else {
                cout << "Original BST (t1) is empty. Load data first." << endl;
            }
            break;
        }
        case 5: { 
            if (!t1.printLevelNodes()) {
                cout << "Tree is empty." << endl;
            }
            break;
        }
            
        case 6:
            if (!t1.printPath()) {
                cout << "Tree is empty." << endl;
            }
            break;
        case 7:
            cout << "Exiting program." << endl;
            break;

        default:
            cout << "Invalid choice. Try again." << endl;
        }
    } while (choice != 7);


    system("pause");
    return 0;
}