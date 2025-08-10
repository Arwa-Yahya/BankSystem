#pragma once
#include"EmployeeManager.h"
#include"DataEntry.h"
#include<iostream>

class AdminManager {

public:

    static Admin* login(int id, string password) {

        vector <Admin>& admins = Admin::getAllAdmins();

        for (Admin& adm : admins) {

            if (adm.getId() == id && adm.getPassword() == password) {
                return &adm;
            }

        }

        cout << "Login failed! Invalid ID or password.\n";

        return nullptr;
    }


    static void back(Admin* adm) {

        AdminOptions(adm);

    }

    static void printAdminMenu() {

        system("cls");

        EmployeeManager::printEmployeeMenu();

        cout << "7: List all employees " << endl
             << "8: Add new employee " << endl
             << "9: Search for employee" << endl
             << "10: Edit employee information" << endl
             << "11: Logout" << endl;


        cout << "\nPlease select an operation (1-11): ";
    }


    static void listAllClients(Admin* adm) {

        EmployeeManager::listAllClients(adm);

    }

    static void newClient(Admin* adm) {

        EmployeeManager::newClient(adm);

    }

    static void searchForClient(Admin* adm) {

        EmployeeManager::searchForClient(adm);

    }

    static void editClientInfo(Admin* adm) {

        EmployeeManager::editClientInfo(adm);

    }

    static void listAllEmployees(Admin* adm) {

        system("cls");

        vector<Employee>employees = FileManager::getAllEmployees();

        if (employees.empty()) {
            cout << "No employees found in the system!" << endl;
        }

        else {
            cout << "===== All Employees =====" << endl;
            for (Employee& e : employees) {
                e.Display();
                cout << "-------------------" << endl;
            }
        }
        system("pause");
    }
    
    static void newEmployee(Admin* adm) {

        system("cls");

        string name = DataEntry::enterName();
        string password = DataEntry::enterPassword();
        double salary = DataEntry::enterSalary();
        int id = FilesHelper::getLastID("EmployeeLastId.txt") + 1;

        Employee e(id, name, password, salary);

        adm->addEmployee(e);


        FileManager::addEmployee(e);
        cout << "\nEmployee added successfully!" << endl;
        system("pause");
    }

    static void searchForEmployee(Admin* adm) {

        system("cls");

        int id;
        cout << "Searching for employee with ID: ";
        cin >> id;

        vector<Employee>& employees = FileManager::getAllEmployees();
        bool found = false;

        for (Employee&e : employees) {
            if (e.getId() == id) {

                cout << "\nEmployee with ID " << id << " found!\n";
                cout << "\n==== Employee Information ====\n";

                e.Display();
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "\nEmployee with ID " << id << " not found!\n";
        }
        system("pause");
    }
    
    static void printEditEmployeeInfoMenu() {

        cout << "1: To edit name " << endl
             << "2: To edit password" << endl
             << "3: To edit salary" << endl
             << "4: To edit both name and password" << endl
             << "5: To edit both name and salary " << endl
             << "6: To edit both password and salary" << endl
             << "7: To edit all information" << endl;

    }

    static void editEmployeeInfo(Admin* adm) {

        system("cls");

        printEditEmployeeInfoMenu();

        string name, password;
        double salary;
        int choice, id;

        cout << "\nPlease enter the operation you need to perform: ";
        cin >> choice;

        cout << "\nPlease enter the employee's id: ";
        cin >> id;

        vector<Employee>& Employees = FileManager::getAllEmployees();
        bool found = false;

        for (Employee& e : Employees) {
            if (e.getId() == id) {
                found = true;

                cout << "\n===== Employee Information =====\n";
                e.Display();
                cout << "--------------------------\n\n";


                name = e.getName();
                password = e.getPassword();
                salary = e.getSalaryEmployee();

                switch (choice) {

                case 1:
                    name = DataEntry::enterName();
                    break;

                case 2:
                    password = DataEntry::enterPassword();
                    break;

                case 3:
                    salary = DataEntry::enterSalary();
                    break;

                case 4:
                    name = DataEntry::enterName();
                    password = DataEntry::enterPassword();
                    break;

                case 5:
                    name = DataEntry::enterName();
                    salary = DataEntry::enterSalary();
                    break;

                case 6:
                    password = DataEntry::enterPassword();
                    salary = DataEntry::enterSalary();
                    break;

                case 7:
                    name = DataEntry::enterName();
                    password = DataEntry::enterPassword();
                    salary = DataEntry::enterSalary();
                    break;

                default:
                    cout << "Invalid choice!\n";
                    system("pause");
                    return;
                }


                e.setName(name);
                e.setPassword(password);
                e.setSalaryEmployee(salary);


                adm->editEmployee(id, name, password, salary);

                FileManager::updateEmployees();
                cout << "\nEmployee information updated successfully!\n";
                system("pause");
                return;
            }
        }

        if (!found) {
            cout << "\nEmployee not found in system!\n";
        }
        system("pause");
    }

    static bool AdminOptions(Admin* adm) {

        system("cls");

        printAdminMenu();

        string newpass;
        int number;
        cin >> number;


        switch (number) 
        {

        case 1:
            system("cls");
            cout << "===== Your Information =====" << endl;
            adm->Display();
            system("pause");
            return true;

        case 2:
            system("cls");
            newpass = DataEntry::enterPassword();

            adm->setPassword(newpass);

            FileManager::updateAdmin(*adm);
            cout << "\nPassword changed successfully!\n";

            system("pause");
            return true;

        case 3:
            system("cls");
            listAllClients(adm);
            return true;

        case 4:
            system("cls");
            newClient(adm);
            return true;

        case 5:
            system("cls");
            searchForClient(adm);
            return true;

        case 6:
            system("cls");
            editClientInfo(adm);
            return true;

        case 7:
            system("cls");
            listAllEmployees(adm);
            return true;

        case 8:
            system("cls");
            newEmployee(adm);
            return true;

        case 9:
            searchForEmployee(adm);
            return true;

        case 10:
            system("cls");
            editEmployeeInfo(adm);
            return true;

        case 11:
            return false;

        default:
            system("cls");
            cout << "Invalid Option!\n";
            system("pause");
            break;
        }

        back(adm);
        return true;
    }

};


