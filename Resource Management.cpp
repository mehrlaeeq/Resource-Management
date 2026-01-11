#include <iostream>
#include <stdexcept> //For standard Exception Functions
#include <string>
using namespace std;

class BankAccount {
protected:
    string name;
    double balance;
public:
    BankAccount(string name, double balance) {
        this->name = name;
        cout << "\nConstructor called for " << name << endl;
        //Checking for Balance Exception
        if (balance < 0) {
            throw invalid_argument("Invalid Balance!");
        }
        this->balance = balance;
        cout << "Account creation successful!" << endl;
    }

    void display() {
        cout << "\nAccount Name: " << name << " |   Balance: " << balance << endl;
    }

    void withdraw(double amount) {
        //Checking for Withdrawal Exception
        if (amount > balance) {
            throw runtime_error("Withdrawal amount exceeds your current balance!");
        }
        balance -= amount;
        cout << "\nWithdrawal successful!" << endl;
        cout << "Amount:  " << amount << "\nBalance: " << balance << endl;
    }

    ~BankAccount() {
        cout << "\nDestructor called for " << name << endl;
    }
};

int main() {
    BankAccount* account = nullptr;
    string name;
    double balance, amount;

    cout << "Enter Account Name: ";
    getline(cin, name);
    cout << "Enter Initial Balance: ";
    cin >> balance;

    try {
        // Dynamically creating account
        account = new BankAccount(name, balance);
        account->display();

        cout << "\nEnter Amount to Withdraw: ";
        cin >> amount;
        account->withdraw(amount);
    }
    catch (invalid_argument& a) {       // Catches constructor exceptions
        cout << "\nAccount creation error: " << a.what() << endl;
        delete account;
    }
    catch (runtime_error& a) {          // Catches withdrawal exceptions
        cout << "\nWithdrawal error: " << a.what() << endl;
    }

    delete account;
    return 0;
}
