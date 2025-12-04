#include <iostream>
using namespace std;

class RegisteredCourse {
public:
    string courseCode;
    RegisteredCourse* next;

    RegisteredCourse(string code = "") {
        courseCode = code;
        next = NULL;
    }
};

class Student {
public:
    int id;
    string name;
    RegisteredCourse* courseHead;  // linked list of registered courses

    Student(int i = 0, string n = "") {
        id = i;
        name = n;
        courseHead = NULL;
    }

    void displayCourses() {
        RegisteredCourse* temp = courseHead;
        if (!temp) {
            cout << "No registered courses.\n";
            return;
        }

        cout << "Registered Courses: ";
        while (temp) {
            cout << temp->courseCode << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

class StudentNode {
public:
    Student data;
    StudentNode* next;

    StudentNode(Student s) : data(s), next(NULL) {}
};

class StudentList {
    StudentNode* head;

public:
    StudentList() : head(NULL) {}

    // =====================================
    // 1. ADD STUDENT
    // =====================================
    void addStudent(Student s) {
        StudentNode* newNode = new StudentNode(s);

        if (!head) {
            head = newNode;
            cout << "Student added successfully!\n";
            return;
        }

        StudentNode* temp = head;
        while (temp->next) temp = temp->next;

        temp->next = newNode;
        cout << "Student added successfully!\n";
    }

    // =====================================
    // 2. SEARCH STUDENT BY ID
    // =====================================
    StudentNode* searchByID(int id) {
        StudentNode* temp = head;

        while (temp) {
            if (temp->data.id == id)
                return temp;
            temp = temp->next;
        }

        return NULL;
    }

    // =====================================
    // 3. SEARCH STUDENT BY NAME
    // =====================================
    StudentNode* searchByName(string name) {
        StudentNode* temp = head;

        while (temp) {
            if (temp->data.name == name)
                return temp;
            temp = temp->next;
        }

        return NULL;
    }

    // =====================================
    // 4. UPDATE STUDENT
    // =====================================
    void updateStudent(int id) {
        StudentNode* node = searchByID(id);

        if (!node) {
            cout << "Student not found!\n";
            return;
        }

        cout << "Enter new name: ";
        cin.ignore();
        getline(cin, node->data.name);

        cout << "Student updated successfully!\n";
    }

    // =====================================
    // 5. DELETE STUDENT
    // =====================================
    void deleteStudent(int id) {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }

        // delete at head
        if (head->data.id == id) {
            StudentNode* temp = head;
            head = head->next;
            delete temp;
            cout << "Student deleted successfully.\n";
            return;
        }

        StudentNode* curr = head;
        StudentNode* prev = NULL;

        while (curr && curr->data.id != id) {
            prev = curr;
            curr = curr->next;
        }

        if (!curr) {
            cout << "Student not found!\n";
            return;
        }

        prev->next = curr->next;
        delete curr;
        cout << "Student deleted successfully.\n";
    }

    // =====================================
    // 6. DISPLAY STUDENT DETAILS
    // =====================================
    void displayStudent(int id) {
        StudentNode* s = searchByID(id);

        if (!s) {
            cout << "Student not found!\n";
            return;
        }

        cout << "Student ID: " << s->data.id << endl;
        cout << "Name: " << s->data.name << endl;

        s->data.displayCourses();
    }

    // =====================================
    // 7. DISPLAY ALL STUDENTS
    // =====================================
    void displayAll() {
        if (!head) {
            cout << "No students available.\n";
            return;
        }

        StudentNode* temp = head;
        while (temp) {
            cout << "\nID: " << temp->data.id;
            cout << "\nName: " << temp->data.name;
            cout << "\nCourses: ";
            temp->data.displayCourses();
            cout << endl;
            temp = temp->next;
        }
    }
};

int main(){

StudentList students;

int ch, id;
string name;

while (true) {
    cout << "\n===== STUDENT MANAGEMENT =====\n";
    cout << "1. Add Student\n";
    cout << "2. Search Student by ID\n";
    cout << "3. Search Student by Name\n";
    cout << "4. Update Student\n";
    cout << "5. Delete Student\n";
    cout << "6. Display Student Details\n";
    cout << "7. Display All Students\n";
    cout << "8. Exit Student Menu\n";
    cout << "Enter choice: ";
    cin >> ch;

    if (ch == 1) {
        cout << "Enter ID: ";
        cin >> id;

        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);

        students.addStudent(Student(id, name));
    }

    else if (ch == 2) {
        cout << "Enter ID: ";
        cin >> id;

        StudentNode* s = students.searchByID(id);
        if (s)
            cout << "Found: " << s->data.name << endl;
        else
            cout << "Not found!\n";
    }

    else if (ch == 3) {
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);

        StudentNode* s = students.searchByName(name);
        if (s)
            cout << "Found: ID = " << s->data.id << endl;
        else
            cout << "Not found!\n";
    }

    else if (ch == 4) {
        cout << "Enter ID to update: ";
        cin >> id;
        students.updateStudent(id);
    }

    else if (ch == 5) {
        cout << "Enter ID to delete: ";
        cin >> id;
        students.deleteStudent(id);
    }

    else if (ch == 6) {
        cout << "Enter ID to display: ";
        cin >> id;
        students.displayStudent(id);
    }

    else if (ch == 7) {
        students.displayAll();
    }

    else break;
}
return 0;
}

