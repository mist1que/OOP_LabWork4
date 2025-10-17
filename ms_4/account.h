/*
    Laboratory Work ¹4
    Topic: Operator Overloading in C++
    Variant: 12

    Class: Account

    Fields:
    - owner          : owner's last name (string)
    - accountNumber  : account number (string)
    - interest       : annual interest rate (double)
    - balance        : amount of money in UAH (double, >= 0)

    Methods:
    - Init(...)           : initialize account with validation
    - Read()              : input data from keyboard
    - Display()           : output account info
    - toString()          : convert account info to string
    - changeOwner(...)    : change the owner of the account
    - deposit(...)        : deposit money
    - withdraw(...)       : withdraw money
    - addInterest()       : apply interest
    - toUSD() / toEUR()   : convert balance to USD / EUR
    - amountToWords()     : get amount as text

    Operator overloading:
    - operator+()         : merge two accounts (sum of balances)
    - operator-()         : withdraw certain amount
    - operator==()        : compare accounts
    - operator<<()        : output account to stream
*/

#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
using namespace std;

class Account {
private:
    string owner;
    string accountNumber;
    double interest;
    double balance;

public:
    // --- Constructors ---
    Account() {
        owner = "Unknown";
        accountNumber = "000000";
        interest = 0.0;
        balance = 0.0;
    }

    Account(const string& o, const string& acc, double perc, double bal) {
        if (!Init(o, acc, perc, bal)) {
            cout << "Warning: invalid account data, using defaults.\n";
            owner = "Unknown";
            accountNumber = "000000";
            interest = 0.0;
            balance = 0.0;
        }
    }

    Account(const Account& other) {
        owner = other.owner;
        accountNumber = other.accountNumber;
        interest = other.interest;
        balance = other.balance;
    }

    // --- Initialization method ---
    bool Init(const string& o, const string& acc, double perc, double bal) {
        if (perc >= 0 && bal >= 0) {
            owner = o;
            accountNumber = acc;
            interest = perc;
            balance = bal;
            return true;
        }
        return false;
    }

    // --- Input and output ---
    void Read() {
        string o, acc;
        double perc, bal;
        bool ok;
        do {
            cout << "Enter owner surname: ";
            cin >> o;
            cout << "Enter account number: ";
            cin >> acc;
            cout << "Enter annual interest rate (%): ";
            cin >> perc;
            cout << "Enter balance (UAH): ";
            cin >> bal;
            ok = Init(o, acc, perc, bal);
            if (!ok) cout << "Error: incorrect values. Try again.\n";
        } while (!ok);
    }

    void Display() const {
        cout << toString();
    }

    string toString() const {
        ostringstream oss;
        oss << "Owner: " << owner << "\n"
            << "Account number: " << accountNumber << "\n"
            << "Interest rate: " << interest << "%\n"
            << "Balance: " << balance << " UAH\n";
        return oss.str();
    }

    // --- Account operations ---
    void changeOwner(const string& newOwner) {
        owner = newOwner;
    }

    void deposit(double amount) {
        if (amount > 0) balance += amount;
        else cout << "Error: deposit must be positive.\n";
    }

    void withdraw(double amount) {
        if (amount > 0 && amount <= balance)
            balance -= amount;
        else
            cout << "Error: insufficient funds or invalid amount.\n";
    }

    void addInterest() {
        balance += balance * (interest / 100.0);
    }

    double toUSD() const {
        const double rate = 42.0;
        return balance / rate;
    }

    double toEUR() const {
        const double rate = 45.0;
        return balance / rate;
    }

    // --- Operator overloading ---

    // Add two accounts (sum of balances)
    Account operator+(const Account& other) const {
        Account result(*this);
        result.balance += other.balance;
        return result;
    }

    // Withdraw money (subtract amount)
    Account operator-(double amount) const {
        Account result(*this);
        if (amount > 0 && amount <= result.balance)
            result.balance -= amount;
        else
            cout << "Error: invalid withdrawal amount.\n";
        return result;
    }

    // Compare accounts by owner and number
    bool operator==(const Account& other) const {
        return (owner == other.owner && accountNumber == other.accountNumber);
    }

    // Output operator
    friend ostream& operator<<(ostream& out, const Account& acc) {
        out << "Owner: " << acc.owner << "\n"
            << "Account number: " << acc.accountNumber << "\n"
            << "Interest rate: " << acc.interest << "%\n"
            << "Balance: " << acc.balance << " UAH\n";
        return out;
    }
};
