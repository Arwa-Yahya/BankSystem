#include "Employee.h"
#include"FileManager.h"

vector<Employee> Employee::employees;

void Employee::addClient(Client& client)
{
	vector<Client> clients = FileManager::getAllClients();
	clients.push_back(client);
	FileManager::updateClients();
}

Client* Employee::searchClient(int id)
{
	vector<Client> clients = FileManager::getAllClients();
	for (Client& client : clients)
	{
		if (client.getId() == id)
		{
			return new Client(client);  
		}
	}
	return nullptr;
}

void Employee::listClient()
{
	vector<Client> clients = FileManager::getAllClients();
	if (clients.empty()) {
		cout << "No clients to list!" << endl;
		return;
	}

	for (Client& client : clients) {
		client.Display();
		cout << endl;
	}
}

void Employee::editClient(int id, string name, string password, double balance)
{

	Client* client = searchClient(id);

	if (client != nullptr) {
		client->setName(name);
		client->setPassword(password);
		client->setBalanceClient(balance);

		FileManager::updateClient(*client);
	}

}