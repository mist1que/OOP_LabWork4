#include "account.h"
#include <iostream>
using namespace std;

int main() {
    cout << "=== Laboratory Work 4: Operator Overloading (Account class) ===\n\n";

    // Create two accounts
    Account acc1("Petrenko", "UA123456", 10, 15000);
    Account acc2("Ivanenko", "UA654321", 8, 8000);

    cout << "Account 1:\n" << acc1 << endl;
    cout << "Account 2:\n" << acc2 << endl;

    // Demonstrate operator +
    cout << "\nOperator + : merging two accounts\n";
    Account acc3 = acc1 + acc2;
    cout << acc3 << endl;

    // Demonstrate operator -
    cout << "Operator - : withdrawing 2000 from Account 1\n";
    Account acc4 = acc1 - 2000;
    cout << acc4 << endl;

    // Demonstrate operator ==
    cout << "Operator == : comparing accounts\n";
    cout << ((acc1 == acc2) ? "Accounts are equal\n" : "Accounts are different\n");

    // Demonstrate other methods
    cout << "\nDepositing 500 to Account 2...\n";
    acc2.deposit(500);
    acc2.Display();

    cout << "\nAdding yearly interest to Account 2...\n";
    acc2.addInterest();
    acc2.Display();

    cout << "\nBalance in USD: " << acc2.toUSD() << " \n";
    cout << "Balance in EUR: " << acc2.toEUR() << " \n";

    return 0;
}
