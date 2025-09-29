#include <iostream>
#include <vector>
#include <string>
#include <ctime>
using namespace std;

// Transaction class
class Transaction {
public:
    string type;
    double amount;
    string date;

    Transaction(string t, double a) {
        type = t;
        amount = a;
        // Store current date/time
        time_t now = time(0);
        date = ctime(&now);
        date.pop_back(); // remove newline
    }

    void display() const {
        cout << date << " | " << type << " | Amount: $" << amount << endl;
    }
};

// Account class
class Account {
private:
    int accountNumber;
    double balance;
    vector<Transaction> transactions;

public:
    Account(int accNum) {
        accountNumber = accNum;
        balance = 0.0;
    }

    int getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }

    void deposit(double amount) {
        if (amount <= 0) {
            cout << "Invalid deposit amount.\n";
            return;
        }
        balance += amount;
        transactions.push_back(Transaction("Deposit", amount));
        cout << "Deposit successful.\n";
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "Invalid withdrawal amount.\n";
            return;
        }
        if (amount > balance) {
            cout << "Insufficient balance.\n";
            return;
        }
        balance -= amount;
        transactions.push_back(Transaction("Withdrawal", amount));
        cout << "Withdrawal successful.\n";
    }

    bool transfer(Account &receiver, double amount) {
        if (amount <= 0) {
            cout << "Invalid transfer amount.\n";
            return false;
        }
        if (amount > balance) {
            cout << "Insufficient balance.\n";
            return false;
        }
        balance -= amount;
        receiver.balance += amount;

        transactions.push_back(Transaction("Transfer Sent", amount));
        receiver.transactions.push_back(Transaction("Transfer Received", amount));

        cout << "Transfer successful.\n";
        return true;
    }

    void showTransactions() const {
        cout << "\n--- Transaction History for Account " << accountNumber << " ---\n";
        if (transactions.empty()) {
            cout << "No transactions yet.\n";
            return;
        }
        for (const auto &t : transactions)
            t.display();
    }

    void showAccountInfo() const {
        cout << "\n--- Account Info ---\n";
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: $" << balance << endl;
        showTransactions();
    }
};

// Customer class
class Customer {
private:
    string name;
    int customerID;
    Account account;

public:
    Customer(string n, int id, int accNum) : account(accNum) {
        name = n;
        customerID = id;
    }

    int getCustomerID() const { return customerID; }
    Account &getAccount() { return account; }

    void displayCustomerInfo() const {
        cout << "\n=== Customer Info ===\n";
        cout << "Name: " << name << endl;
        cout << "Customer ID: " << customerID << endl;
        account.showAccountInfo();
    }
};

// Main program
int main() {
    vector<Customer> customers;
    int choice;

    do {
        cout << "\n========== Banking System ==========\n";
        cout << "1. Create New Customer\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Transfer Funds\n";
        cout << "5. View Account Info\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            string name;
            int id, accNum;
            cout << "Enter Customer Name: ";
            cin >> name;
            cout << "Enter Customer ID: ";
            cin >> id;
            cout << "Enter Account Number: ";
            cin >> accNum;
            customers.push_back(Customer(name, id, accNum));
            cout << "Customer and Account Created Successfully.\n";
        } 
        else if (choice == 2) {
            int id;
            double amount;
            cout << "Enter Customer ID: ";
            cin >> id;
            for (auto &c : customers) {
                if (c.getCustomerID() == id) {
                    cout << "Enter amount to deposit: ";
                    cin >> amount;
                    c.getAccount().deposit(amount);
                    goto end;
                }
            }
            cout << "Customer not found.\n";
            end:;
        } 
        else if (choice == 3) {
            int id;
            double amount;
            cout << "Enter Customer ID: ";
            cin >> id;
            for (auto &c : customers) {
                if (c.getCustomerID() == id) {
                    cout << "Enter amount to withdraw: ";
                    cin >> amount;
                    c.getAccount().withdraw(amount);
                    goto end2;
                }
            }
            cout << "Customer not found.\n";
            end2:;
        } 
        else if (choice == 4) {
            int senderID, receiverID;
            double amount;
            cout << "Enter Sender Customer ID: ";
            cin >> senderID;
            cout << "Enter Receiver Customer ID: ";
            cin >> receiverID;
            cout << "Enter Transfer Amount: ";
            cin >> amount;

            Customer *sender = nullptr;
            Customer *receiver = nullptr;

            for (auto &c : customers) {
                if (c.getCustomerID() == senderID)
                    sender = &c;
                if (c.getCustomerID() == receiverID)
                    receiver = &c;
            }

            if (sender && receiver)
                sender->getAccount().transfer(receiver->getAccount(), amount);
            else
                cout << "Invalid customer ID(s).\n";
        } 
        else if (choice == 5) {
            int id;
            cout << "Enter Customer ID: ";
            cin >> id;
            for (auto &c : customers) {
                if (c.getCustomerID() == id) {
                    c.displayCustomerInfo();
                    goto end3;
                }
            }
            cout << "Customer not found.\n";
            end3:;
        }

    } while (choice != 6);

    cout << "Thank you for using the Banking System.\n";
    return 0;
}
