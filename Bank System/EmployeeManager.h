#pragma once
#include"FileManager.h"
#include"FilesHelper.h"
#include"DataEntry.h"
#include<iostream>

class EmployeeManager {
public:

    static Employee* login(int id, string password)
    {
        vector <Employee>& employees = Employee::getAllEmployees();

        for (Employee& emp : employees) {

            if (emp.getId() == id && emp.getPassword() == password) {

                return &emp;
            }
        }

        cout << "Login failed! Invalid ID or password.\n";
        return nullptr;
    }


    static void back(Employee* emp)
    {
        EmployeeOptions(emp);
    }


    static void printEmployeeMenu()
    {
        system("cls");

        cout << "1: Display your information" << endl
             << "2: Change your password" << endl
             << "3: List all clients " << endl
             << "4: Add new client" << endl
             << "5: Search for client" << endl
             << "6: Edit client information" << endl;

    }

    static void printLogout() {

        cout << "7: Logout" << endl;

        cout << "\nPlease select an operation (1-7): ";
    }

    static void listAllClients(Employee* emp)
    {

        system("cls");

        vector<Client> clients = FileManager::getAllClients();

        if (clients.empty()) {
            cout << "No clients found in the system!" << endl;
        }

        else {
            cout << "===== All Clients =====" << endl;
            for (Client& c : clients) {
                c.Display();
                cout << "-------------------" << endl;
            }
        }
        system("pause");

    }

    static void newClient(Employee* emp)
    {
        system("cls");

        string name = DataEntry::enterName();
        string password = DataEntry::enterPassword();
        double balance = DataEntry::enterBalance();
        int id = FilesHelper::getLastID("ClientLastId.txt") + 1;

        Client c(id, name, password, balance);

        emp->addClient(c);

       
        FileManager::addClient(c);
        cout << "\nClient added successfully!" << endl;
        system("pause");
       
    }

    static void searchForClient(Employee* emp)
    {
        system("cls");

        int id;
        cout << "Searching for client with ID: ";
        cin >> id;

        vector<Client> clients = FileManager::getAllClients();
        bool found = false;

        for (Client& c : clients) {
            if (c.getId() == id) {

                cout << "\nClient with ID " << id << " found!\n";
                cout << "\n==== Client Information ====\n";

                c.Display();
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "\nClient with ID " << id << " not found!\n";
        }
        system("pause");
    }

    static void printEditClientInfoMenu()
    {
        system("cls");

        cout << "1: To edit name " << endl
             << "2: To edit password" << endl
             << "3: To edit balance" << endl
             << "4: To edit both name and password" << endl
             << "5: To edit both name and balance " << endl
             << "6: To edit both password and balance" << endl
             << "7: To edit all information" << endl;

    }

    static void editClientInfo(Employee* emp) {

        system("cls"); 

        printEditClientInfoMenu();

        string name, password;
        double balance;
        int choice, id;

        cout << "\nPlease enter the operation you need to perform: ";
        cin >> choice;

        cout << "\nPlease enter the client's id: ";
        cin >> id;

        vector<Client> clients = FileManager::getAllClients();
        bool found = false;

        for (Client& c : clients) {
            if (c.getId() == id) {
                found = true;

                cout << "\n===== Client Information =====\n";
                c.Display();
                cout << "--------------------------\n\n";

                
                name = c.getName();
                password = c.getPassword();
                balance = c.getBalanceClient();

                
                switch (choice) {
                case 1:
                    name = DataEntry::enterName();
                    break;

                case 2:
                    password = DataEntry::enterPassword();
                    break;

                case 3:
                    balance = DataEntry::enterBalance();
                    break;

                case 4:
                    name = DataEntry::enterName();
                    password = DataEntry::enterPassword();
                    break;

                case 5:
                    name = DataEntry::enterName();
                    balance = DataEntry::enterBalance();
                    break;

                case 6:
                    password = DataEntry::enterPassword();
                    balance = DataEntry::enterBalance();
                    break;

                case 7:
                    name = DataEntry::enterName();
                    password = DataEntry::enterPassword();
                    balance = DataEntry::enterBalance();
                    break;

                default:
                    cout << "Invalid choice!\n";
                    system("pause");
                    return;
                }

                
                c.setName(name);
                c.setPassword(password);
                c.setBalanceClient(balance);

               
                emp->editClient(id, name, password, balance);

                
                FileManager::updateClients();
                cout << "\nClient information updated successfully!\n";
                system("pause");
                return;
            }
        }

        if (!found) {
            cout << "\nClient not found in system!\n";
        }
        system("pause");
    }

    static bool EmployeeOptions(Employee* emp)
    {
        system("cls");

        printEmployeeMenu();
        printLogout();

        string newpass;
        int number;
        cin >> number;

        switch (number)
        {

        case 1:
            system("cls");
            cout << "===== Your Information =====" << endl;
            emp->Display();
            system("pause");
            return true;

        case 2:
            system("cls");
            newpass = DataEntry::enterPassword();

            emp->setPassword(newpass);

            FileManager::updateEmployee(*emp);
            cout << "\nPassword changed successfully!\n";

            system("pause");
            return true;

        case 3:
            system("cls");
            listAllClients(emp);
            return true;

        case 4:
            system("cls");
            newClient(emp);
            return true;

        case 5:
            system("cls");
            searchForClient(emp);
            return true;

        case 6:
            system("cls");
            editClientInfo(emp);
            return true;

        case 7:
            system("cls");
            return false;
           

        default:
            system("cls");
            cout << "Invalid option!\n";
            system("pause");
            break;
        }

        back(emp);
        return true;
    }

};

