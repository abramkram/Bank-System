#include <iostream>
#include<string>
#include<vector>
using namespace std;

//ﬂ·«” «”«”Ï
class person {
protected:
	int id;
	string name, password;
	
public:
	person(int i, string n, string p) {
		id = i;
		name = n;
		password = p;
	
	}
	// setar 
	void setname(const string& n) { name = n; }
	void setpassword(const string& p) { password = p; }
	
	//getters
	int getid() { return id; }
	string getname() { return name; }
	string getpassword() { return password; }

};

// Client Module

class Client : public person {
	double balance;

public:
	Client(int i, string n, string p, double b) : person(i, n, p) {
		balance = b;
	}
	void setbalance(double b) { balance = b; }
	// login  «·œŒÊ·
	bool login(int entreId, string enterpassword) {
		if (id == entreId && password == enterpassword) {
			cout << "Login successful!" << endl;
			return true;
		}
		else
		{
			cout << "Login failed!" << endl;
			return false;
		}

	}
	//deposit  «·«Ìœ«⁄
	void deposit(double amount) {
		balance += amount;
		cout << "deposit succssful new balance " << balance << endl;
	}

	//withdraw  «·”Õ» 
	void withdraw(double amount) {
		if (amount <= balance) {
			balance -= amount;
			cout << "Withdrawal successful! New balance: " << balance << endl;
		}
		else
		{
			cout << "Insufficient balance!" << endl;

		}
	}

	// check balance  «·«” ⁄·«„
	void checkBalance() {
		cout << "Your current balance is: " << balance << endl;

	}

	// transfer  «· ÕÊÌ·
	void transfer(Client& receiver, double amount) {
		//  Õﬁﬁ „‰ «·„»·€
		if (amount <= 0) {
			cout << "Invalid transfer amount!" << endl;
			return;
		}
		// ⁄œ„ «· ÕÊÌ· ·‰›” «·Õ”«»
		if (receiver.id == id) {
			cout << "Cannot transfer to the same account!" << endl;
			return;

		}
		// «· «ﬂœ „‰ ÊÃÊœ —’Ìœ
		if (amount <= balance) {
			balance -= amount;
			receiver.balance += amount;
			cout << "Transfer successful! Your new balance: " << balance << endl;

		}
		else
		{
			cout << "Insufficient balance for transfer!" << endl;

		}
	}
};
	



	//Employee Module

	class employee : public person {
		double salary;
		// Œ“Ì‰ «·⁄„·«¡
		vector<Client>clients;

	public:
		employee(int i, string n, string p, double s) :person(i, n, p) {
			salary = s;


		}
		double getsalary() { return salary; }
		void setsalary(double s) { salary = s; }

		// login  «·œŒÊ·
		bool login(int entreId, string enterpassword) {
			if (id == entreId && password == enterpassword) {
				cout << "Login successful!" << endl;
				return true;
			}
			else
			{
				cout << "Login failed!" << endl;
				return false;
			}
		}
	
			//Œ«’ »«·⁄„·«¡
			
			//add new client  «÷«›… ⁄„Ì· ÃœÌœ
			void addnewClient(Client c) {
				clients.push_back(c);
				cout << "Client added successfully!" << endl;

			}
// search for clients by id«·»ÕÀ ⁄‰ «·⁄„·«¡
	void searchClintbyId(int searchId) {
		for (int i = 0; i < clients.size(); i++) {
			if (clients[i].getid() == searchId) {
				cout << "Client found!" << endl;
					cout << "Name: " << clients[i].getname() << endl;
						cout << "ID: " << clients[i].getid() << endl;
						return;
					}
				}

				cout << "Client not found!" << endl;
	
	}
	// list all clients. ﬁ«∆„… «·⁄„·«¡
	void listallclients() {
		if (clients.empty()) {
			cout << "No clients found!" << endl;
			return;
		}

		for (int i = 0; i < clients.size(); i++) {
			cout << "Name: " << clients[i].getname() << endl;
			cout << "ID: " << clients[i].getid() << endl;
		
		}
	}
	//editClient  ⁄œÌ· »Ì«‰«  «·⁄„Ì· 
	void editClient() {
		int id;
		cout << "Enter client ID to edit: ";
		cin >> id;

		bool found = false;

		for (int i = 0; i < clients.size(); i++) {
			if (clients[i].getid() == id) {
				found = true;

				cout << "Client found!" << endl;
				cout << "1. Edit name" << endl;
				cout << "2. Edit password" << endl;
				cout << "3. Edit balance" << endl;
				cout << "Choose option: ";

				int choice;
				cin >> choice;

				if (choice == 1) {
					string newName;
					cout << "Enter new name: ";
					cin >> newName;
					clients[i].setname(newName);
				}
				else if (choice == 2) {
					string newPass;
					cout << "Enter new password: ";
					cin >> newPass;
					clients[i].setpassword(newPass);
				}
				else if (choice == 3) {
					double newBalance;
					cout << "Enter new balance: ";
					cin >> newBalance;
					clients[i].setbalance(newBalance);
				}

				cout << "Client updated successfully!" << endl;
				break;
			}
		}

		if (!found) {
			cout << "Client not found!" << endl;
		}
	}
	//  display their info ⁄—÷ »Ì«‰«  «·⁄„Ì· 
	void displayInfo() {
		cout << "Employee Information:" << endl;
		cout << "Name: " << getname() << endl;
		cout << "ID: " << getid() << endl;
		cout << "Password: " << getpassword() << endl;
		cout << "Salary: " << salary << endl;
	}

	};
	
	//Admin Module
	// Admin Module
	class Admin : public employee {
	private:
		vector<employee> employees; // Â‰« »‰Œ“‰ «·„ÊŸ›Ì‰ «··Ì «·√œ„‰ »Ì÷Ì›Â„

	public:
		// Constructor
		Admin(int i, string n, string p, double s) : employee(i, n, p, s) {}

		// Add new employee - ≈÷«›… „ÊŸ› ÃœÌœ
		void addNewEmployee(employee e) {
			employees.push_back(e);
			cout << "Employee added successfully!" << endl;
		}

		// Search for employee by ID - «·»ÕÀ ⁄‰ „ÊŸ›
		void searchEmployeeById(int searchId) {
			for (int i = 0; i < employees.size(); i++) {
				if (employees[i].getid() == searchId) {
					cout << "Employee found!" << endl;
					cout << "Name: " << employees[i].getname() << endl;
					cout << "ID: " << employees[i].getid() << endl;
					cout << "Salary: " << employees[i].getsalary() << endl;
					return;
				}
			}
			cout << "Employee not found!" << endl;
		}

		// List all employees - ⁄—÷ ﬂ· «·„ÊŸ›Ì‰
		void listAllEmployees() {
			if (employees.empty()) {
				cout << "No employees found!" << endl;
				return;
			}

			cout << "=== Employees List ===" << endl;
			for (int i = 0; i < employees.size(); i++) {
				cout << "Name: " << employees[i].getname() << endl;
				cout << "ID: " << employees[i].getid() << endl;
				cout << "Salary: " << employees[i].getsalary() << endl;
				cout << "-------------------------" << endl;
			}
		}

		// Edit employee info -  ⁄œÌ· »Ì«‰«  „ÊŸ›
		void editEmployee() {
			int id;
			cout << "Enter Employee ID to edit: ";
			cin >> id;

			bool found = false;
			for (int i = 0; i < employees.size(); i++) {
				if (employees[i].getid() == id) {
					found = true;
					cout << "Employee found!" << endl;
					cout << "1. Edit name" << endl;
					cout << "2. Edit password" << endl;
					cout << "3. Edit salary" << endl;
					cout << "Choose option: ";

					int choice;
					cin >> choice;

					if (choice == 1) {
						string newName;
						cout << "Enter new name: ";
						cin >> newName;
						employees[i].setname(newName);
					}
					else if (choice == 2) {
						string newPass;
						cout << "Enter new password: ";
						cin >> newPass;
						employees[i].setpassword(newPass);
					}
					else if (choice == 3) {
						double newSalary;
						cout << "Enter new salary: ";
						cin >> newSalary;
						employees[i].setsalary(newSalary);
					}

					cout << "Employee updated successfully!" << endl;
					break;
				}
			}

			if (!found) {
				cout << "Employee not found!" << endl;
			}
		}

		// Display admin info - ⁄—÷ »Ì«‰«  «·√œ„‰
		void displayAdminInfo() {
			cout << "Admin Information:" << endl;
			cout << "Name: " << getname() << endl;
			cout << "ID: " << getid() << endl;
			cout << "Salary: " << getsalary() << endl;
			cout << "-------------------------" << endl;
		}
	};

	
	
		int main() {
			// ≈‰‘«¡ «·√œ„‰ «·√”«”Ì
			Admin admin1(1, "Akram", "1234", 20000);

			// ≈‰‘«¡ „ÊŸ›Ì‰
			employee emp1(101, "slama", "111", 7000);
			employee emp2(102, "yoseef", "222", 7500);

			// ≈÷«›… «·„ÊŸ›Ì‰ ⁄‰ ÿ—Ìﬁ «·√œ„‰
			admin1.addNewEmployee(emp1);
			admin1.addNewEmployee(emp2);

			// ⁄—÷ «·„ÊŸ›Ì‰
			admin1.listAllEmployees();

			// ≈‰‘«¡ ⁄„·«¡
			Client c1(201, "Karmen", "pass1", 10000);
			Client c2(202, "Slama", "pass2", 5000);

			// «·„ÊŸ› Ì÷Ì› «·⁄„·«¡
			emp1.addnewClient(c1);
			emp1.addnewClient(c2);

			// ⁄—÷ ﬂ· «·⁄„·«¡
			emp1.listallclients();

			//  Ã—»… ⁄„Ì· Ì”Õ» ÊÌÊœ⁄
			cout << "\n=== Client Operations ===\n";
			c1.deposit(2000);
			c1.withdraw(1500);
			c1.transfer(c2, 1000);
			c1.checkBalance();

			// «·√œ„‰ Ì⁄œ· »Ì«‰«  „ÊŸ›
			cout << "\n=== Admin Edit Employee ===\n";
			admin1.editEmployee();

			// ⁄—÷ „⁄·Ê„«  «·√œ„‰
			cout << "\n=== Admin Info ===\n";
			admin1.displayAdminInfo();

			// ⁄—÷ „⁄·Ê„«  «·„ÊŸ›
			cout << "\n=== Employee Info ===\n";
			emp1.displayInfo();

			cout << "\nProgram finished successfully.\n";
			return 0;
		}

	
	
	
