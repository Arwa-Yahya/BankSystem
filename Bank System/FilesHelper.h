#pragma once
#include <fstream>
#include"Parser.h"


using namespace std;

class FilesHelper {

public:

    static void saveLastID(string fileName, int id) {

        ofstream file;

        file.open(fileName);

        file << id;

        file.close();

    }

    static int getLastID(string fileName) {

        ifstream file;

        file.open(fileName);

        string id;

        file >> id;

        return stoi(id);
    }

    static void saveClient(Client& c) {
        string clientsFileName = "Clients.txt";
        string clientLastIdFile = "ClientLastId.txt";

        ofstream file(clientsFileName, ios::app);
        if (!file.is_open()) {
            cout << "Failed to open " << clientsFileName << " for writing!" << endl;
            return;
        }

        stringstream ss;
        ss << c.getId() << ',' << c.getName() << ',' << c.getPassword() << ',' << c.getBalanceClient();
        string clientDataLine = ss.str();


        //cout << "Adding client data: " << clientDataLine << endl;

        file << clientDataLine << endl;


        //cout << "Client data written to " << clientsFileName << endl;

        file.close();


        int lastId = getLastID(clientLastIdFile);
        saveLastID(clientLastIdFile, lastId + 1);
    }

    static void saveEmployee(Employee& e) {

        string employeesFileName = "Employees.txt";

        string employeeLastIdFile = "EmployeeLastId.txt";


        ofstream file(employeesFileName, ios::app);
        if (!file.is_open()) {
            cout << "Failed to open " << employeesFileName << " for writing!" << endl;
            return;
        }

        stringstream ss;
        ss << e.getId() << ',' << e.getName() << ',' << e.getPassword() << ',' << e.getSalaryEmployee();
        string employeeDataLine = ss.str();


        //cout << "Adding employee data: " << employeeDataLine << endl;

        file << employeeDataLine << endl;


        //cout << "Employee data written to " << employeesFileName << endl;

        file.close();


        int lastId = getLastID(employeeLastIdFile);
        saveLastID(employeeLastIdFile, lastId + 1);
    }

    static void saveAdmin(Admin& a) {

        string adminsFileName = "Admins.txt";

        string adminLastIdFile = "AdminLastId.txt";

        ofstream file(adminsFileName, ios::app);
        if (!file.is_open()) {
            cout << "Failed to open " << adminsFileName << " for writing!" << endl;
            return;
        }

        stringstream ss;
        ss << a.getId() << ',' << a.getName() << ',' << a.getPassword() << ',' << a.getSalaryAdmin();
        string adminDataLine = ss.str();

        //cout << "Adding admin data: " << adminDataLine << endl;

        file << adminDataLine << endl;


        //cout << "Admin data written to " << adminsFileName << endl;

        file.close();


        int lastId = getLastID(adminLastIdFile);
        saveLastID(adminLastIdFile, lastId + 1);
    }

    static vector<Client>& getClients() {
        
        Client::setAllClients({});
        ifstream file("Clients.txt");
        string line;
        while (getline(file, line)) {
            Client::getAllClients().push_back(Parser::parseToClient(line));
        }
        return Client::getAllClients();
    }

    static vector<Employee>& getEmployees() {
        Employee::setAllEmployees({});

        ifstream file("Employees.txt");
        string line;

        while (getline(file, line)) {
            Employee::getAllEmployees().push_back(Parser::parseToEmployee(line));
        }

        return Employee::getAllEmployees();
    }

    static vector<Admin>& getAdmins() {
        Admin::setAllAdmins({});

        ifstream file("Admins.txt");
        string line;

        while (getline(file, line)) {
            Admin::getAllAdmins().push_back(Parser::parseToAdmin(line));
        }

        return Admin::getAllAdmins();
    }


    static void clearFile(string fileName, string lastIdFile) {

        ofstream file1, file2;

        file1.open(fileName, ios::trunc);
        file1.close();

        file2.open(lastIdFile, ios::trunc);
        file2 << 0;
        file2.close();

    }
};




