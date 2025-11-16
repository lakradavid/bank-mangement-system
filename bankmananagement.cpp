#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

class BankAccount {
    long long accountNumber;
    string name;
    float balance;

public:
    void createAccount() {
        while (true) {
            cout << "\nEnter 11-digit Account Number: ";
            cin >> accountNumber;

            if (accountNumber >= 10000000000 && accountNumber <= 99999999999) {
                break;
            } else {
                cout << "Invalid account number! Please enter exactly 11 digits.\n";
            }
        }

        cout << "Enter Account Holder Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void displayAccount() const {
        cout << "\n|------------------------|";
        cout << "\n    ACCOUNT DETAILS";
        cout << "\n|------------------------|";
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nHolder Name    : " << name;
        cout << fixed << setprecision(2);
        cout << "\nCurrent Balance: Rs. " << balance << endl;
    }

    void deposit(float amount) {
        balance += amount;
        cout << "Rs. " << amount << " deposited successfully.\n";
    }

    void withdraw(float amount) {
        if (amount <= balance) {
            balance -= amount;
            cout << "Rs. " << amount << " withdrawn successfully.\n";
        } else {
            cout << "Insufficient balance!\n";
        }
    }

    long long getAccountNumber() const {
        return accountNumber;
    }

    string getName() const {
        return name;
    }

    float getBalance() const {
        return balance;
    }

    void saveToFile(ofstream& fout) const {
        fout << accountNumber << "," << name << "," << balance << endl;
    }
};

// Save all accounts to file 
void saveAllAccountsToFile(BankAccount accounts[], int total) {
    ofstream fout("accounts.txt");
    for (int i = 0; i < total; i++) {
        accounts[i].saveToFile(fout);
    }
    fout.close();
}

// Find account by account number
int findAccount(BankAccount accounts[], int total, long long accNo) {
    for (int i = 0; i < total; i++) {
        if (accounts[i].getAccountNumber() == accNo)
            return i;
    }
    return -1;
}

// Menu Display
void displayMenu() {
    cout << "\n!*****************************************!";
    cout << "\n    ---BANK ACCOUNT MANAGEMENT SYSTEM---";
    cout << "\n!*****************************************!";
    cout << "\n    | Press 1 to Create New Account |";
    cout << "\n    |     Press 2 to Deposit        |";
    cout << "\n    |    Press 3 to Withdraw        |";
    cout << "\n    |Press 4 to Display Account Info|";
    cout << "\n    |   Press 5 to Delete Account   |";
    cout << "\n    |     Press 6 to Exit!          |";
    cout << "\n******************************************";
    cout << "\n        Please Enter your choice: ";
}

int main() {
    BankAccount accounts[100];
    int totalAccounts = 0;

    int choice;
    do {
        displayMenu();
        cin >> choice;

        if (choice == 1) {
            accounts[totalAccounts].createAccount();
            totalAccounts++;
            saveAllAccountsToFile(accounts, totalAccounts);
        } 
        else if (choice == 2) {
            long long accNo;
            float amount;
            cout << "Enter 11-digit Account Number: ";
            cin >> accNo;
            int index = findAccount(accounts, totalAccounts, accNo);
            if (index != -1) {
                cout << "Enter amount to deposit: ";
                cin >> amount;
                accounts[index].deposit(amount);
                saveAllAccountsToFile(accounts, totalAccounts);
            } else {
                cout << "Account not found.\n";
            }
        } 
        else if (choice == 3) {
            long long accNo;
            float amount;
            cout << "Enter 11-digit Account Number: ";
            cin >> accNo;
            int index = findAccount(accounts, totalAccounts, accNo);
            if (index != -1) {
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                accounts[index].withdraw(amount);
                saveAllAccountsToFile(accounts, totalAccounts);
            } else {
                cout << "Account not found.\n";
            }
        } 
        else if (choice == 4) {
            long long accNo;
            cout << "Enter 11-digit Account Number: ";
            cin >> accNo;
            int index = findAccount(accounts, totalAccounts, accNo);
            if (index != -1) {
                accounts[index].displayAccount();
            } else {
                cout << "Account not found.\n";
            }
        } 
        else if (choice == 5) {
            long long accNo;
            cout << "Enter 11-digit Account Number to delete: ";
            cin >> accNo;
            int index = findAccount(accounts, totalAccounts, accNo);
            if (index != -1) {
                for (int i = index; i < totalAccounts - 1; i++) {
                    accounts[i] = accounts[i + 1];
                }
                totalAccounts--;
                saveAllAccountsToFile(accounts, totalAccounts);
                cout << "Account deleted successfully.\n";
            } else {
                cout << "Account not found.\n";
            }
        } 
        else if (choice == 6) {
            cout << "Exiting... Thank you for using our service.\n";
        } 
        else {
            cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 6);

    return 0;
}
