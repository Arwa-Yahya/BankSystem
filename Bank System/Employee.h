#pragma once
#include"Person.h"
#include"Client.h"



class Employee : public Person {
protected:

	double salary;
	static vector<Employee> employees;

public:

	Employee(int id, string name, string password, double salary) :
		Person(id, name, password)
	{
		setSalaryEmployee(salary);

	}


	void setSalaryEmployee(double salary) {

		if (Validation::validate_Salary(salary))
			this->salary = salary;
		else throw
			runtime_error("Salary isn't right ");

	}


	string getPassword() { return password; }

	double getSalaryEmployee() { return salary; }


	static vector<Employee>& getAllEmployees() 
	{
		return employees;
	}

	static void setAllEmployees(const vector<Employee>& emps) 
	{
		employees = emps;

	}


	void addClient(Client& client);

	Client* searchClient(int id);

	void listClient();

	void editClient(int id, string name, string password, double balance);

	void Display() {

		Person::Display();
		cout << "Salary : " << salary << endl;
	}

};
