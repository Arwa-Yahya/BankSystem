#pragma once
#include "FilesHelper.h"
#include "DataSourceInterface.h"


class FileManager : public DataSourceInterface
{
public:

    static void addClient(Client& client) {
        FilesHelper::saveClient(client);
    }

    static void addEmployee(Employee& employee) {
        FilesHelper::saveEmployee(employee);
    }

    static void addAdmin(Admin& admin) {
        FilesHelper::saveAdmin(admin);
    }

    static vector<Client>& getAllClients() {
        return FilesHelper::getClients();
    }

    static vector<Employee>& getAllEmployees() {
        return FilesHelper::getEmployees();
    }

    static vector<Admin>& getAllAdmins() {
        return FilesHelper::getAdmins();
    }

    static void removeAllClients() {
        FilesHelper::clearFile("Clients.txt", "ClientLastId.txt");
    }

    static void removeAllEmployees() {
        FilesHelper::clearFile("Employees.txt", "EmployeeLastId.txt");
    }

    static void removeAllAdmins() {
        FilesHelper::clearFile("Admins.txt", "AdminLastId.txt");
    }

    static void getAllData() {
        getAllClients();
        getAllEmployees();
        getAllAdmins();
    }

    static void updateClients() {
        vector<Client>& clients = Client::getAllClients();

        removeAllClients();

        int id = 0;
        for (Client& c : clients) {
            id++;
            FilesHelper::saveClient(c);
        }

        FilesHelper::saveLastID("ClientLastId.txt", id);
    }

    static void updateClient(Client updatedClient) {

        vector<Client>& clients = Client::getAllClients();

        for (Client& c : clients) {

            if (c.getId() == updatedClient.getId()) {
                c = updatedClient;
                break;
            }

        }

        updateClients();

    }


    static void updateEmployees() {
        vector<Employee>& employees = Employee::getAllEmployees();

        removeAllEmployees();

        int id = 0;
        for (Employee& e : employees) {
            id++;
            FilesHelper::saveEmployee(e);
        }

        FilesHelper::saveLastID("EmployeeLastId.txt", id);
    }

    static void updateEmployee(Employee updatedEmployee) {

        vector<Employee>& employees = Employee::getAllEmployees();

        for (Employee& e : employees) {

            if (e.getId() == updatedEmployee.getId()) {
                e = updatedEmployee;
                break;
            }

        }

        updateEmployees();
    }


    static void updateAdmins() {
        vector<Admin>& admins = Admin::getAllAdmins();

        removeAllAdmins();

        int id = 0;
        for (Admin& a : admins) {
            id++;
            FilesHelper::saveAdmin(a);
        }

        FilesHelper::saveLastID("AdminLastId.txt", id);
    }

    static void updateAdmin(Admin updatedAdmin) {

        vector<Admin>& admins = Admin::getAllAdmins();

        for (Admin& a : admins) {

            if (a.getId() == updatedAdmin.getId()) {
                a = updatedAdmin;
                break;

            }
        }

        updateAdmins();
    }


};
