#include <iostream>
#include <string>
#include "accounts.h"
#include "cash.h"
using namespace std;

int main() {
    addAccount("1234", "1111", 5000);
    string card, pin;
    cout << "Card number: ";
    cin >> card;
    if (!accounts.count(card)) {
        cout << "Card not found\n";
        return 0;
    }
    addCustomer(card);
    card = nextCustomer();

    Account *a = nullptr;
    while (!a && !accounts[card].locked) {
        cout << "PIN: ";
        if (!(cin >> pin)) return 0;
        a = login(card, pin);
    }
    if (!a) {
        cout << "Card locked\n";
        return 0;
    }

    openMenu("main");
    int n;
    while (!menus.empty()) {
        if (menus.top() == "main") {
            cout << "1 Balance  2 Withdraw  3 Deposit"
                    "  4 Statement  0 Exit: ";
            if (!(cin >> n)) break;
            if (n == 0) goBack();
            else if (n == 1) showBalance(*a);
            else if (n == 2) openMenu("Withdraw");
            else if (n == 3) openMenu("Deposit");
            else if (n == 4) miniStatement(*a);
        } else {
            string type = menus.top();
            cout << type << " amount (0 = back): ";
            if (!(cin >> n)) break;
            bool ok = false;
            if (n != 0)
                ok = type == "Withdraw"
                         ? withdraw(a->balance, n)
                         : deposit(a->balance, n);
            if (ok) addHistory(*a, type + " " + to_string(n));
            goBack();
        }
    }
}
