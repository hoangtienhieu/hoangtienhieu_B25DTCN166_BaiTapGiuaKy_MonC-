#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Employee {
private:
    int id;
    string name;
    float salary;

public:
    Employee() {
        id = 0;
        name = "";
        salary = 0;
    }

    Employee(int id, string name, float salary) {
        this->id = id;
        this->name = name;
        this->salary = salary;
    }

    void input(int id) {
        this->id = id;

        cin.ignore();
        do {
            cout << "Nhap ten nhan vien: ";
            getline(cin, name);
            if (name.empty()) {
                cout << "Ten khong duoc de trong" << endl;
            }
        } while (name.empty());

        do {
            cout << "Nhap luong nhan vien: ";
            cin >> salary;
            if (cin.fail() || salary <= 0) {
                cout << "Luong khong hop le" << endl;
                cin.clear();
                cin.ignore(1000, '\n');
            }
        } while (salary <= 0);
    }

    void printInfo() {
        cout << "ID: " << id
             << " - Ten: " << name
             << " - Luong: " << salary << endl;
    }

    int getId() {
        return id;
    }

    void setSalary(float salary) {
        this->salary = salary;
    }
};

class EmployeeManager {
private:
    vector<Employee> list;
    int nextId;

public:
    EmployeeManager() {
        nextId = 3001;
    }

    void addEmployee() {
        Employee e;
        e.input(nextId);
        list.push_back(e);
        nextId++;
    }

    void showAll() {
        if (list.empty()) {
            cout << "Danh sach nhan vien rong" << endl;
            return;
        }

        for (int i = 0; i < list.size(); i++) {
            list[i].printInfo();
        }
    }

    void updateSalaryById() {
        int id;
        cout << "Nhap ma nhan vien: ";
        cin >> id;

        for (int i = 0; i < list.size(); i++) {
            if (list[i].getId() == id) {
                float salary;
                do {
                    cout << "Nhap luong moi: ";
                    cin >> salary;
                    if (cin.fail() || salary <= 0) {
                        cout << "Luong khong hop le" << endl;
                        cin.clear();
                        cin.ignore(1000, '\n');
                    }
                } while (salary <= 0);

                list[i].setSalary(salary);
                return;
            }
        }

        cout << "Khong tim thay nhan vien" << endl;
    }

    void deleteById() {
        int id;
        cout << "Nhap ma nhan vien: ";
        cin >> id;

        for (int i = 0; i < list.size(); i++) {
            if (list[i].getId() == id) {
                list.erase(list.begin() + i);
                return;
            }
        }

        cout << "Khong tim thay nhan vien" << endl;
    }

    void menu() {
        int choice;
        do {
            cout << endl;
            cout << "+-----------------------------------+" << endl;
            cout << "|            MENU CHINH             |" << endl;
            cout << "+-----------------------------------+" << endl;
            cout << "| 1. Them nhan vien                 |" << endl;
            cout << "| 2. Hien thi danh sach             |" << endl;
            cout << "| 3. Cap nhat luong                 |" << endl;
            cout << "| 4. Xoa nhan vien                  |" << endl;
            cout << "| 5. Thoat                          |" << endl;
            cout << "+-----------------------------------+" << endl;
            cout << "Chon chuc nang: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    addEmployee();
                    break;
                case 2:
                    showAll();
                    break;
                case 3:
                    updateSalaryById();
                    break;
                case 4:
                    deleteById();
                    break;
                case 5:
                    break;
                default:
                    cout << "Lua chon khong hop le" << endl;
            }
        } while (choice != 5);
    }
};

int main() {
    EmployeeManager manager;
    manager.menu();
    return 0;
}

