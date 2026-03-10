#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <conio.h>

using namespace std;

// Structure used to store account information
struct Account {
    string website;
    string username;
    string password;
};

vector<Account> accounts;
string getHiddenPassword();

// Saves all accounts to a text file
void saveToFile() {
    ofstream file ("accounts.txt");

    for (int i=0; i<accounts.size(); i++) {
        file << accounts[i].website << " "
             << accounts[i].username << " "
             << accounts[i].password << endl;
    }
    file.close();
}

// Loads saved accounts from the file at program startup
void loadFromFile() {
    ifstream file("accounts.txt");

    Account acc;

    while (file >> acc.website >> acc.username >> acc.password) {
        accounts.push_back(acc);
    }

    file.close();
}

// Function that adds an account
void addAccount() {
    Account acc;

    cout << "Website: ";
    cin >> acc.website;

    cout << "Username: ";
    cin >> acc.username;

    cout << "Password: ";
    acc.password = getHiddenPassword();

    accounts.push_back(acc);
    saveToFile();

    cout << "\nAccount saved!\n";
}

// Function that shows all accounts
void showAccounts() {

    if (accounts.empty()) {
        cout << "\nNo accounts saved.\n";
        return;
    }

    cout << "\nSaved accounts:\n";

    for (int i = 0; i < accounts.size(); i++) {
        cout << i << " - "
             << accounts[i].website << " | "
             << accounts[i].username << endl;
    }

    int index;
    cout << "\nEnter the account number to see the password (-1 to exit): ";
    cin >> index;

    if (index == -1) {
        return;
    }

    if (index >= 0 && index < accounts.size()) {
        cout << "\nPassword: " << accounts[index].password << endl;
    }
    else {
        cout << "Invalid index.\n";
    }
}

// Function that deletes accounts
void deleteAccount() {

    if(accounts.empty()) {
        cout << "\nNo accounts to delete.\n";
        return;
    }

    cout << "\nSaved accounts: \n";

    for (int i = 0; i < accounts.size(); i++) {
    cout << i << " - "
         << accounts[i].website << " | "
         << accounts[i].username << endl;
}
    int index;
    cout << "\nEnter the account number to delete: ";
    cin >> index;

    if (index >= 0 && index < accounts.size()) {
        accounts.erase(accounts.begin() + index);
        saveToFile();

        cout << "Account successfully deleted.\n";
    } else {
        cout << "Invalid index.\n";
    }
}

// Function that searches for an account
void searchAccount() {

    if (accounts.empty()) {
        cout << "\nNo account saved.\n";
        return;
    }

    string searchWebsite;
    cout << "\nEnter the name of the site to search for: ";
    cin >> searchWebsite;

    bool found = false;

    for (int i=0; i<accounts.size(); i++) {
        if (accounts[i].website == searchWebsite) {
            cout << "\nAccount found:\n";
            cout << "Website: " << accounts[i].website << endl;
            cout << "Username: " << accounts[i].username << endl;
            cout << "Password: " << accounts[i].password << endl;
            cout << "-------------------\n";
            found = true; 
        }
    }

    if (!found) {
        cout << "\nNo account found for this site.\n";
    }
}

// Account sorting function
void sortAccounts() {
    sort(accounts.begin(), accounts.end(), [](const Account& a, const Account& b) {
        return a.website < b.website;
    });

    saveToFile();

    cout << "\nAccount sorted by website.\n";
}


string getHiddenPassword() {

    string password = "";
    char ch;

    while (true) {

        ch = _getch();

        if (ch == 13) { // ENTER
            break;
        }

        if (ch == 8) { // BACKSPACE
            if (!password.empty()) {
                password.pop_back();
                cout << "\b \b";
            }
        }
        else {
            password += ch;
            cout << "*";
        }
    }

    cout << endl;
    return password;
}


int main() {
    loadFromFile();
    int choice;

    do {
        cout << "\n=== PASSWORD MANAGER ===\n";
        cout << "1. Add account\n";
        cout << "2. Show accounts\n";
        cout << "3. Delete account\n";
        cout << "4. Search account\n";
        cout << "5. Sort accounts\n";
        cout << "6. Exit\n";
        cout << "Choice: ";

        cin >> choice;

        switch(choice) {
            case 1:
                addAccount();
                break;

            case 2:
                showAccounts();
                break;

            case 3:
                deleteAccount();
                break;

            case 4:
                searchAccount();
                break;

            case 5:
                sortAccounts();
                break;

            case 6:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice\n";
        }
    }   while (choice != 6);
    return 0;
}