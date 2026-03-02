#include <iostream>
#include <vector>
#include <cstring>

using namespace std;

// ---------------- BASE CLASS ----------------
class Employee {
protected:
    char* name;
    int age;

public:
    Employee(const char* n, int a) : age(a) {
        name = new char[strlen(n) + 1];
        strcpy(name, n);
    }

    virtual void display() const {
        cout << "Name: " << name << ", Age: " << age << endl;
    }

    virtual double calculateSalary() const = 0;

    // Intentionally NOT virtual destructor (debug this!)
    ~Employee() {
        delete[] name;
        cout << "Employee destructor called\n";
    }
};

// ---------------- DERIVED CLASS ----------------
class Developer : public Employee {
private:
    int projects;
    double* bonus;

public:
    Developer(const char* n, int a, int p)
        : Employee(n, a), projects(p) {
        bonus = new double(1000.0);
    }

    void display() const override {
        Employee::display();
        cout << "Projects: " << projects << endl;
    }

    double calculateSalary() const override {
        return 50000 + projects * 2000 + *bonus;
    }

    void updateBonus(double b) {
        *bonus = b;
    }

    ~Developer() {
        delete bonus;
        cout << "Developer destructor called\n";
    }
};

// ---------------- FUNCTION WITH POINTER BUG ----------------
void faultyFunction(Employee* emp) {
    cout << "Inside faultyFunction\n";
    emp->display();

    // Logical bug possibility
    if (emp->calculateSalary() > 100000)
        cout << "High Earner\n";
}

// ---------------- MEMORY LEAK FUNCTION ----------------
void memoryLeakExample() {
    int* arr = new int[5];
    arr[10] = 100;  // Out of bounds (segfault possibility)
    // delete[] arr;  // intentionally commented (memory leak)
}

// ---------------- DANGLING POINTER EXAMPLE ----------------
Employee* createTempEmployee() {
    Developer dev("TempDev", 30, 2);
    return &dev;   // Returning address of local variable (danger!)
}

// ---------------- MAIN ----------------
int main() {

    vector<Employee*> staff;

    staff.push_back(new Developer("Alice", 28, 3));
    staff.push_back(new Developer("Bob", 35, 5));

    for (auto emp : staff) {
        emp->display();
        cout << "Salary: " << emp->calculateSalary() << endl;
        cout << "----------------------\n";
    }

    faultyFunction(staff[0]);

    // Uncomment one-by-one for debugging practice
    // memoryLeakExample();

    // Employee* temp = createTempEmployee();
    // temp->display();   // Dangling pointer crash

    for (auto emp : staff) {
        delete emp;  // Polymorphic delete issue here
    }

    return 0;
}

