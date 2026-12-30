#ifndef ACCOUNTS_H
#define ACCOUNTS_H
#include <iostream>
#include <list>
#include <string>
#include <unordered_map>

struct Account {
    std::string pin;
    int balance = 0;
    int attempts = 0;
    bool locked = false;
    std::list<std::string> history;
};

inline std::unordered_map<std::string, Account> accounts;

inline void addAccount(const std::string &card,
                       const std::string &pin, int balance) {
    Account a;
    a.pin = pin;
    a.balance = balance;
    accounts[card] = a;
}

inline Account *login(const std::string &card,
                      const std::string &pin) {
    auto it = accounts.find(card);
    if (it == accounts.end() || it->second.locked)
        return nullptr;
    Account &a = it->second;
    if (a.pin != pin) {
        a.attempts++;
        if (a.attempts >= 3) a.locked = true;
        return nullptr;
    }
    a.attempts = 0;
    return &a;
}

inline void showBalance(const Account &a) {
    std::cout << "Balance: " << a.balance << "\n";
}

inline void addHistory(Account &a, const std::string &entry) {
    a.history.push_back(entry);
}

inline void miniStatement(const Account &a) {
    int skip = static_cast<int>(a.history.size()) - 5;
    for (const std::string &entry : a.history) {
        if (skip-- > 0) continue;
        std::cout << entry << "\n";
    }
}

#endif
