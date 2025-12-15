#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

class Employee {
private:
    string name;
    int id;
    double salary;
public:
    Employee(string name, int id, double salary) {
        this->name = name;
        this->id = id;
        this->salary = salary;
    }
    string getName() const {
        return name;
    }
    int getId() const {
        return id;
    }
    virtual double getSalary() const {
        return salary;
    }
    void setSalary(double newSalary) {
        salary = newSalary;
    }
};

class Manager : public Employee {
private:
    string department;
public:
    Manager(string name, int id, double salary, string department)
        : Employee(name, id, salary) {
        this->department = department;
    }
    double getSalary() const override {
        return Employee::getSalary() * 1.1;
    }
    string getDepartment() const {
        return department;
    }
};

bool isValidEmployeeData(const string& name, int id, double salary) {
    if (name == "" || id <= 0 || salary < 0) {
        return false;
    }
    return true;
}

void saveToFile(const Employee employees[], int size, const string& filename) {
    ofstream file(filename);
    for (int i = 0; i < size; i++) {
        file << employees[i].getId() << " "
             << employees[i].getName() << " "
             << employees[i].getSalary() << endl;
    }
    file.close();
}

int main() {
    vector<Employee> employees;
    employees.reserve(5);

    for (int i = 0; i < 3; i++) {
        string name;
        int id;
        double salary;
        cin >> name >> id >> salary;

        if (!isValidEmployeeData(name, id, salary)) {
            cout << "Invalid data" << endl;
            continue;
        }

        employees.push_back(Employee(name, id, salary));
    }

    for (int i = 0; i < employees.size(); i++) {
        cout << "ID: " << employees[i].getId()
             << ", Name: " << employees[i].getName()
             << ", Salary: " << employees[i].getSalary() << endl;
    }

    saveToFile(employees.data(), employees.size(), "employees.txt");

    Employee* arrOfEmp[4];
    arrOfEmp[0] = new Employee("Luna", 1, 13000);
    arrOfEmp[1] = new Employee("Scara", 2, 13200);
    arrOfEmp[2] = new Manager("Galina", 3, 14000, "Door Slam Prevention Squad");
    arrOfEmp[3] = new Manager("Sasha", 4, 14500, "Division of Questionable Decisions");

    for (int i = 0; i < 4; i++) {
        cout << arrOfEmp[i]->getSalary() << endl;
        delete arrOfEmp[i];
    }

    return 0;
}
