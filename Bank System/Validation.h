#pragma once
#include <iostream>
using namespace std;
#include <vector>

class Validation
{
public:

	static bool validate_Name(string name) {

		if (name.length() < 5 || name.length() > 20) {

			return false;
		}


		for (int i = 0; i < name.length(); i++) {

			if (!(isalpha(name[i]) || name[i] == ' ')) {

				return false;

			}
		}

		return true;
	}

	static bool validate_Password(string password) {

		if (password.length() < 8 || password.length() > 20) {

			return false;
		}


		for (int i = 0; i < password.length(); i++) {

			if (password[i] == ' ') {

				return false;

			}
		}

		return true;
	}

	static bool validate_Balance(double balance) {

		return balance >= 1500;
	}

	static bool validate_Salary(double salary)
	{
		return (salary >= 5000);
	}

	static bool validate_Amount(double amount, double balance)
	{
		return amount > 0 && amount <= balance;
	}


};



