#pragma once
#include"Employee.h"


class Admin : public Employee {

    static vector<Admin> allAdmins;


public:

    Admin(int id, string name, string password, double salary) :
        Employee(id, name, password, salary) {
    }

    void setSalaryAdmin(double salary) {

        if (Validation::validate_Salary(salary))
            this->salary = salary;
        else throw
            runtime_error("Salary isn't right ");

    }

    double getSalaryAdmin() { return salary; }


    static void setAllAdmins(const vector<Admin>& admins) {
        allAdmins = admins;
    }

    static vector<Admin>& getAllAdmins() {
        return allAdmins;
    }


    static void addAdmin(const Admin& admin) {
        allAdmins.push_back(admin);
    }

    static Admin* searchAdmin(int id) {
        for (Admin& admin : allAdmins) {
            if (admin.getId() == id) {
                return &admin;
            }
        }
        return nullptr;
    }

    static void listAdmins() {
        if (allAdmins.empty()) {
            cout << "No admins to list!" << endl;
            return;
        }

        for (Admin& admin : allAdmins) {
            admin.Display();
            cout << endl;
        }
    }

    static void editAdmin(int id, string name, string password, double salary) {
        Admin* admin = searchAdmin(id);
        if (admin != nullptr) {
            admin->setName(name);
            admin->setPassword(password);
            admin->setSalaryEmployee(salary);
        }
    }

    void addEmployee(Employee& employee);

    Employee* searchEmployee(int id);

    void listEmployee();

    void editEmployee(int id, string name, string password, double balance);

};


