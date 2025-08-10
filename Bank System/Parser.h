#pragma once
#include<sstream>
#include"Client.h"
#include"Employee.h"
#include"Admin.h"

class Parser {
public:
    
    static vector<string> split(const string& line, char spliter = ',') {

        vector <string> finalData;

        stringstream bd(line);

        string token;

        while (getline(bd, token, spliter)) {
            finalData.push_back(token);
        }

        return finalData;
    }

    static Client parseToClient(const string& line) {

        vector<string> finalData = split(line);

        if (finalData.size() != 4) {
            throw invalid_argument("invalid client data");
        }

        int id = stoi(finalData[0]);
        string name = finalData[1];
        string password = finalData[2];
        double balance = stod(finalData[3]);

        return Client(id, name, password, balance);
    }

    static Employee parseToEmployee(const string& line) {

        vector<string> finalData = split(line);

        if (finalData.size() != 4) {
            throw invalid_argument("invalid employee data");
        }

        int id = stoi(finalData[0]);
        string name = finalData[1];
        string password = finalData[2];
        double salary = stod(finalData[3]);

        return Employee(id, name, password, salary);
    }

    static Admin parseToAdmin(const string& line) {

        vector<string> finalData = split(line);

        if (finalData.size() != 4) {
            throw invalid_argument("invalid admin data");
        }

        int id = stoi(finalData[0]);
        string name = finalData[1];
        string password = finalData[2];
        double salary = stod(finalData[3]);

        return Admin(id, name, password, salary);
    }


};

