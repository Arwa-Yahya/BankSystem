#include "Admin.h"
#include"FileManager.h"

vector<Admin> Admin::allAdmins;


void Admin::addEmployee(Employee& employee)
{
    vector<Employee> employees = FileManager::getAllEmployees();
    employees.push_back(employee);
    FileManager::updateEmployees();
}

Employee* Admin::searchEmployee(int id)
{
    vector<Employee> employee = FileManager::getAllEmployees();
    for (Employee& employee : employee)
    {
        if (employee.getId() == id)
        {
            return new Employee(employee);
        }
    }
    return nullptr;
}

void Admin::listEmployee()
{
    vector<Employee> employees = FileManager::getAllEmployees();
    if (employees.empty()) {
        cout << "No clients to list!" << endl;
        return;
    }

    for (Employee& Employee : employees) {
        Employee.Display();
        cout << endl;
    }
}

void Admin::editEmployee(int id, string name, string password, double salary)
{

    Employee* emp = searchEmployee(id);

    if (emp != nullptr) {
        emp->setName(name);
        emp->setPassword(password);
        emp->setSalaryEmployee(salary);

        FileManager::updateEmployee(*emp);
    }

}