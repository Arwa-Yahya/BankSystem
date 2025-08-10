#pragma once
#include<string>
#include"Validation.h"

class DataEntry
{
public:

	static string enterName() {

		string name;

		while (true) {

			cout << "Enter the new name: ";
			cin.ignore();
			getline(cin, name);

			if (Validation::validate_Name(name))
				return name;

			else
				cout << "Error: the name must be alphabetic chars and min size 5 and max size 20 \n";

		}
	}


	static string enterPassword() {

		string password;

		while (true) {

			cout << "Enter the new password: ";
			cin >> password;

			if (Validation::validate_Password(password))
				return password;

			else
				cout << "Error: the Password must be with min size 8 and max size 20 without spaces\n";

		}
	}


	static double enterBalance() {

		double balance;

		while (true) {

			cout << "Enter the new balance: ";
			cin >> balance;

			if (Validation::validate_Balance(balance))
				return balance;


			else
				cout << "Error: Balance must be ≥ 1500\n";

		}
	}


	static double enterSalary() {

		double salary;

		while (true) {

			cout << "Enter the slary: ";
			cin >> salary;

			if (Validation::validate_Salary(salary))
				return salary;


			else
				cout << "Error: Salary must be ≥ 5000\n";


		}
	}



};





