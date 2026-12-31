#ifndef CASH_H
#define CASH_H
#include <iostream>
#include <queue>
#include <stack>
#include <string>

const int NOTES[4] = {500, 100, 50, 20};

inline bool dispense(int amount, int i, int count[4]) {
    if (i == 4) return amount == 0;
    for (int n = amount / NOTES[i]; n >= 0; n--) {
        count[i] = n;
        if (dispense(amount - n * NOTES[i], i + 1, count))
            return true;
    }
    return false;
}

inline bool withdraw(int &balance, int amount) {
    int count[4] = {0};
    if (amount <= 0 || amount > balance || amount % 10 != 0
        || !dispense(amount, 0, count)) {
        std::cout << "Withdrawal rejected\n";
        return false;
    }
    balance -= amount;
    for (int i = 0; i < 4; i++)
        if (count[i] > 0)
            std::cout << NOTES[i] << " x " << count[i] << "\n";
    return true;
}

inline bool deposit(int &balance, int amount) {
    if (amount <= 0) return false;
    balance += amount;
    return true;
}

inline std::queue<std::string> customers;

inline void addCustomer(const std::string &card) {
    customers.push(card);
}

inline std::string nextCustomer() {
    if (customers.empty()) return "";
    std::string card = customers.front();
    customers.pop();
    return card;
}

inline std::stack<std::string> menus;

inline void openMenu(const std::string &name) {
    menus.push(name);
}

inline void goBack() {
    if (!menus.empty()) menus.pop();
}

#endif
