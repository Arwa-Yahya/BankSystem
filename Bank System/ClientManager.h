#pragma once
#include"FileManager.h"
#include"DataEntry.h"
#include<iostream>

class ClientManager {

public:


    static Client* login(int id, string password) {

        vector <Client>&clients = Client::getAllClients();

        for (Client& c : clients) {
            if (c.getId() == id && c.getPassword() == password) {
                return &c;
            }
        }

        cout << "Login failed! Invalid ID or password.\n";
        return nullptr;
    }


    static void back(Client* client) {

        ClientOptions(client);

    }


    static void printClientMenu() {

        system("cls");

        cout << "1: Display your information" << endl 
             << "2: Check balance" << endl
             << "3: Deposit" << endl
             << "4: Withdraw" << endl
             << "5: Transfer" << endl
             << "6: Change password" << endl
             << "7: Logout" << endl;

        cout << "\nPlease select an operation (1-7): ";

    }


    static bool ClientOptions(Client* c1) {

        system("cls");

        printClientMenu();

        string newPass;
        double amount;
        int number, id;

        cin >> number;

        switch (number)
        {

        case 1:
            system("cls");
            cout << "===== Your Information =====" << endl;
            c1->Display();
            system("pause");
            break;

        case 2:
            system("cls");
            c1->checkBalance();
            system("pause");
            break;

        case 3:
            system("cls");
            cout << "Enter the amount to deposit: ";
            cin >> amount;

            c1->deposit(amount);
            FileManager::updateClient(*c1);
            cout << "\nDeposit Successful!\n";
            cout << "Your New Balance: " << c1->getBalanceClient() << " EGP\n";
            system("pause");
            break;

        case 4: {
            system("cls");
            cout << "Enter the amount to withdraw : ";
            cin >> amount;

            auto result = c1->withdraw(amount);

            if (result.second) {
                cout << "\nWithdraw Successful!\nNew Balance: " << result.first << endl;

                FileManager::updateClient(*c1);
            }
            else {
                cout << "\nWithdraw Failed!\nInsufficient Balance or Invalid Amount." << endl;
            }

            system("pause");
            break;
        }

        case 5: {
            system("cls");
            cout << "Enter Id of The Other Client : ";
            cin >> id;

            Client* c2 = nullptr;

            vector<Client> clients = FileManager::getAllClients();

            for (Client& c : clients) {

                if (c.getId() == id) {
                    c2 = &c;
                    break;
                }

            }

            if (c2 == nullptr) {
                cout << "Invalid Id\n";
                break;
            }

            cout << "\nEnter the Amount to Transfer: ";
            cin >> amount;

            auto result = c1->transferTo(amount, *c2);

            if (result.second) {
                cout << "\nTransfer Successful!\n";
                cout << "Your New Balance: " << result.first << " EGP\n";
                cout << "Recipient's New Balance: " << c2->getBalanceClient() << " EGP\n";

                FileManager::updateClient(*c1);
                FileManager::updateClient(*c2);
            }
            else {
                cout << "Transfer Failed!\n Insufficient Balance or Invalid Amount." << endl;
            }

            system("pause");
            break;
        }

        case 6:
            system("cls");
            newPass = DataEntry::enterPassword();

            c1->setPassword(newPass);

            FileManager::updateClient(*c1);

            cout << "\nPassword changed successfully!\n";
            system("pause");
            break;

        case 7:
            return false;

        default:
            system("cls");
            cout << "Invalid option\n";
            system("pause");
            return false;
        }

        back(c1);
        return true;
    }

};


