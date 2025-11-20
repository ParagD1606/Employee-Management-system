#include <iostream>
#include <string>
using namespace std;

class employee {
public:
    string name;
    int id;
    int salary;
    string tasks[6];
    int taskCount;
    employee* next;
    employee* prev;

    employee(string n, int i, int sal) {
        name = n;
        id = i;
        salary = sal;
        taskCount = 0;
        for (int i = 0; i < 5; i++)
            tasks[i] = "";
        next = nullptr;
        prev = nullptr;
    }

    void displayInfo() {
        cout << "Name: " << name << endl;
        cout << "ID: " << id << endl;
        cout << "Salary: " << salary << endl;
        cout << "Tasks:" << endl;
        for (int i = 0; i < taskCount; i++) {
            if (tasks[i] != ""){
                cout << "- " << tasks[i] << endl;
            }
        }
    }

    void completeTask() {
        cout << "Enter task number to complete : ";
        int taskNum;
        cin >> taskNum;
        if (taskNum >= 0 && taskNum < taskCount) {
            tasks[taskNum] = "";
            cout << "Task completed" << endl;
        } 
        else {
            cout << "Invalid task number" << endl;
        }
    }
};

class manager {
private:
    string password;
    string name;
    int nextID;

public:
    employee* head;
    employee* tail;

    manager(string n, string pass) {
        name = n;
        password = pass;
        head = NULL;
        tail = NULL;
        nextID = 1;
    }

    string getPassword() { return password; }

    void addEmployee() {
        string name;
        int salary;
        cout << "Enter employee name: ";
        cin >> name;
        cout << "Enter employee salary: ";
        cin >> salary;
        employee* newEmp = new employee(name, nextID++, salary);

        if (head == NULL) {
            head = tail = newEmp;
        } 
        else {
            tail->next = newEmp;
            newEmp->prev = tail;
            tail = newEmp;
        }
        cout << "Employee added successfully!" << endl;
    }

    void viewAllEmployees() {
        if (!head) {
            cout << "No employees found!" << endl;
            return;
        }
        employee* temp = head;
        while (temp) {
            temp->displayInfo();
            cout << "-----------------------------------" << endl;
            temp = temp->next;
        }
    }

    void viewAllEmployeesReverse() {
        if (!tail) {
            cout << "No employees found" << endl;
            return;
        }
        employee* temp = tail;
        while (temp != NULL) {
            temp->displayInfo();
            cout << "---------------------------------" << endl;
            temp = temp->prev;
        }
    }

    void updateEmployee() {
        int id;
        cout << "Enter employee ID to update: ";
        cin >> id;
        employee* temp = head;
        while (temp) {
            if (temp->id == id) {
                cout << "Enter new name: ";
                cin >> temp->name;
                cout << "Enter new salary: ";
                cin >> temp->salary;
                cout << "Employee updated successfully!" << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Employee not found!" << endl;
    }

    void deleteEmployee() {
        int id;
        cout << "Enter employee ID to delete: ";
        cin >> id;

        if (head == NULL) {
            cout << "No employees to delete" << endl;
            return;
        }

        employee* temp = head;
        while (temp != NULL) {
            if (temp->id == id) {
                if (temp == head && temp == tail) {
                    head = tail = NULL;
                } 
                else if (temp == head) {
                    head = head->next;
                    head->prev = NULL;
                } 
                else if (temp == tail) {
                    tail = tail->prev;
                    tail->next = nullptr;
                } 
                else {
                    temp->prev->next = temp->next;
                    temp->next->prev = temp->prev;
                }
                delete temp;
                cout << "Employee deleted successfully!" << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Employee not found" << endl;
    }

    void assignTask() {
        int id;
        cout << "Enter employee ID to assign task: ";
        cin >> id;
        employee* temp = head;
        while (temp != NULL) {
            if (temp->id == id) {
                if(temp->taskCount == 5){ 
                    cout<<"You cannot assign more task to employee";
                    return;
                }
                string task;
                cout << "Enter task: ";
                cin >> task;
                temp->tasks[temp->taskCount++] = task;
                cout << "Task assigned successfully!" << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Employee not found!" << endl;
    }

    employee* findEmployee(int id) {
        employee* temp = head;
        while (temp != NULL) {
            if (temp->id == id)
                return temp;
            temp = temp->next;
        }
        return NULL;
    }
};

int main() {
    manager m("Red", "Ranger");
    bool running = true;

    while (running) {
        cout << "\n--- Employee Management System ---" << endl;
        cout << "1. Login as Manager" << endl;
        cout << "2. Login as Employee" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        int choice;
        cin >> choice;

        switch (choice) {
        case 1: {
            string password;
            cout << "Enter password: ";
            cin >> password;
            if (password == m.getPassword()) {
                bool loggedIn = true;
                while (loggedIn) {
                    cout << "\n--- Manager Menu ---" << endl;
                    cout << "1. Add Employee" << endl;
                    cout << "2. View All Employees (Forward)" << endl;
                    cout << "3. View All Employees (Reverse)" << endl;
                    cout << "4. Update Employee" << endl;
                    cout << "5. Delete Employee" << endl;
                    cout << "6. Assign Task" << endl;
                    cout << "7. Logout" << endl;
                    cout << "Enter your choice: ";
                    int c;
                    cin >> c;
                    switch (c) {
                    case 1:
                        m.addEmployee();
                        break;
                    case 2:
                        m.viewAllEmployees();
                        break;
                    case 3:
                        m.viewAllEmployeesReverse();
                        break;
                    case 4:
                        m.updateEmployee();
                        break;
                    case 5:
                        m.deleteEmployee();
                        break;
                    case 6:
                        m.assignTask();
                        break;
                    case 7:
                        loggedIn = false;
                        break;
                    default:
                        cout << "Invalid choice!" << endl;
                    }
                }
            } else
                cout << "Invalid password!" << endl;
            break;
        }

        case 2: {
            cout << "Enter your Employee ID: ";
            int id;
            cin >> id;
            employee* emp = m.findEmployee(id);
            if (emp == NULL) {
                cout << "Employee not found!" << endl;
                break;
            }

            bool loggedIn = true;
            while (loggedIn) {
                cout << "\n--- Employee Menu ---" << endl;
                cout << "1. View Info" << endl;
                cout << "2. Complete Task" << endl;
                cout << "3. Logout" << endl;
                cout << "Enter your choice: ";
                int ec;
                cin >> ec;
                switch (ec) {
                case 1:
                    emp->displayInfo();
                    break;
                case 2:
                    for (int j = 0; j < emp->taskCount; j++) {
                        if (emp->tasks[j] != ""){
                            cout << j << ": " << emp->tasks[j] << endl;
                        }
                    }
                    emp->completeTask();
                    break;
                case 3:
                    loggedIn = false;
                    break;
                default:
                    cout << "Invalid choice!" << endl;
                }
            }
            break;
        }

        case 3:
            running = false;
            cout << "Goodbye!" << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }
    }
    return 0;
}