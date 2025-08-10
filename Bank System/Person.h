#pragma once
#include"Validation.h"
#include <fstream>
#include <sstream>


class Person {
protected:

	string name, password;
	int id;

public:

	Person(int id, string name, string password) :
		id(id)
	{
		setName(name);
		setPassword(password);
	}


	//Setters
	void setName(string name) {

		if (Validation::validate_Name(name))
			this->name = name;
		else throw
			runtime_error("invalid name , please enter again ");

	}

	void setPassword(string password) {

		if (Validation::validate_Password(password))
			this->password = password;
		else throw
			runtime_error("invalid password , please try again");

	}

	void setId(int id) { this->id = id; }


	//Getters
	string getName() { return name; }

	int getId() { return id; }


	void Display() {

		cout << "ID : " << id << endl
			<< "Name : " << name << endl;
	}

};



