#pragma once
#include"Person.h"

class Client : public Person {

	double balance;
	static vector<Client> clients;

public:

	Client(int id, string name, string password, double balance)
		:Person(id, name, password)
	{

		setBalanceClient(balance);

	}


	void setBalanceClient(double balance) {

		if (Validation::validate_Balance(balance))
			this->balance = balance;
		else throw
			runtime_error("invalid balance");

	}


	string getPassword() { return password; }

	double getBalanceClient() { return balance; }


	static void setAllClients(const vector<Client>& newClients) {
		clients = newClients;
	}

	static vector<Client>& getAllClients() {
		return clients; 
	}


	double deposit(double amount) {

		if (amount > 0) {

			balance += amount;

			return balance;
		}

		throw runtime_error("invalid amount");

	}


	pair<double, bool>withdraw(double amount) {

		if (Validation::validate_Amount(amount, balance)) {

			balance -= amount;

			return { balance,true };
		}

		return { balance,false };
	}


	pair<double, bool>transferTo(double amount, Client& recipient) {

		if (Validation::validate_Amount(amount, balance)) {

			withdraw(amount);

			recipient.deposit(amount);

			return { balance,true };
		}

		return { balance,false };
	}


	void checkBalance() {

		cout << "Current balance: " << balance << endl;

	}


	void Display() {

		Person::Display();
		cout << "Balance: " << balance << endl;

	}

		

};


