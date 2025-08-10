#pragma once
#include"ClientManager.h"
#include"EmployeeManager.h"
#include"AdminManager.h"
#include <Windows.h>
#include<iostream>
using namespace std;

class Screens
{
public:

    static void bankName() {

        cout << "\t\t\t\t@@@    @@@  @   @  @@@  @@@    @@@@@   @@@   @   @  @   @ " << endl;
        cout << "\t\t\t\t@  @  @   @ @   @   @   @      @   @  @   @  @@  @  @  @  " << endl;
        cout << "\t\t\t\t@@@   @   @ @   @   @   @@@    @@@@   @@@@@  @ @ @  @@@   " << endl;
        cout << "\t\t\t\t@  @  @   @ @   @   @   @      @   @  @   @  @  @@  @  @ " << endl;
        cout << "\t\t\t\t@  @   @@@   @@@    @   @@@    @@@@@  @   @  @   @  @   @ " << endl;
    }

    static void welcome() {

        system("color F0");

        cout << "\n\n\n\n\n\n";

        cout << "\t\t\t\t@   @  @@@  @     @@@   @@@   @    @  @@@    @@@   @@@  " << endl;
        cout << "\t\t\t\t@   @  @    @    @     @    @ @ @@ @  @       @   @   @ " << endl;
        cout << "\t\t\t\t@   @  @@@  @    @     @    @ @@  @@  @@@     @   @   @ " << endl;
        cout << "\t\t\t\t@ @ @  @    @    @     @    @ @    @  @       @   @   @ " << endl;
        cout << "\t\t\t\t@@@@@  @@@  @@@   @@@   @@@   @    @  @@@     @    @@@  " << endl;


        cout << "\n\n";

        bankName();
        Sleep(3000);
        system("cls");
    }

    static void loginOptions() {

        system("cls");

        cout << "1: Admin" << endl;
        cout << "2: Employee" << endl;
        cout << "3: Client" << endl;

        cout << "\nLogin as: ";

    }


    static int loginAs() {

        loginOptions();

        int choice;
        cin >> choice;

        if (choice > 3 || choice < 1) {

            invalid(choice);

        }

        else {
            system("cls");
            return choice;
        }
    }


    static void invalid(int choice) {

        system("cls");

        cout << "Invalid Id or password, please try again.\n";

        loginScreen(choice);
    }


    static void logout() {

        system("cls");

        loginScreen(loginAs());
    }


    static void loginScreen(int c) {

        string password;
        int id;

        cout << "Enter the id: ";
        cin >> id;

        cout << "Enter the password: ";
        cin >> password;


        switch (c)
        {

        case 1: {

            Admin* admin = AdminManager::login(id, password);

            if (admin != nullptr) {
                while(AdminManager::AdminOptions(admin));
                logout();
                return;
            }

            else invalid(1);
            return;
        }

        case 2: {

            Employee* employee = EmployeeManager::login(id, password);

            if (employee != nullptr) {
                while(EmployeeManager::EmployeeOptions(employee));
                logout();
                return;
            }

            else invalid(2);
            break;
        }

        case 3: {

            Client* client = ClientManager::login(id, password);

            if (client != nullptr) {
                while(ClientManager::ClientOptions(client));
                logout();
                return;
            }

            else invalid(3);
            break;
        }

        default:
            system("cls");
            loginOptions();


        }
    }


    static void runApp() {

        FileManager::getAllData();

        welcome();

        loginScreen(loginAs());

    }


};




