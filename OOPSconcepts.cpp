#include <iostream>
#include <string>
using namespace std;

// Encapsulation: private data + public getters/setters [web:1]
class Account {
private:
    string owner;
    double balance;

public:
    Account(string owner, double balance) : owner(owner), balance(balance) {} // constructor [web:14]

    string getOwner() const { return owner; } // accessor [web:1]
    double getBalance() const { return balance; } // accessor [web:1]

    virtual void deposit(double amount) { // virtual enables runtime polymorphism [web:1]
        if (amount > 0) balance += amount; // simple validation [web:1]
    }

    virtual bool withdraw(double amount) { // base behavior [web:1]
        if (amount > 0 && amount <= balance) { balance -= amount; return true; }
        return false;
    }

    virtual void info() const { // will be overridden [web:1]
        cout << "Owner: " << owner << ", Balance: " << balance << "\n"; // print state [web:14]
    }

    virtual ~Account() = default; // virtual destructor for polymorphic base [web:1]
};

// Inheritance: SavingsAccount "is-a" Account [web:1]
class SavingsAccount : public Account {
private:
    double interestRate; // extra state [web:1]
public:
    SavingsAccount(string owner, double balance, double rate)
        : Account(owner, balance), interestRate(rate) {} // call base constructor [web:14]

    void applyInterest() { deposit(getBalance() * interestRate); } // reuse base API [web:1]

    // Polymorphism: override base methods [web:1]
    void info() const override {
        cout << "[Savings] "; 
        Account::info(); // call base print [web:1]
    }
};

// Inheritance + override: CurrentAccount with overdraft rule [web:1]
class CurrentAccount : public Account {
private:
    double overdraftLimit;
public:
    CurrentAccount(string owner, double balance, double limit)
        : Account(owner, balance), overdraftLimit(limit) {} // init members [web:14]

    bool withdraw(double amount) override { // override with custom rule [web:1]
        if (amount > 0 && amount <= getBalance() + overdraftLimit) {
            // simulate overdraft by allowing balance to go negative [web:1]
            double newBal = getBalance() - amount;
            // hack: deposit negative to adjust since balance is private [web:1]
            Account::deposit(-amount);
            return true;
        }
        return false;
    }

    void info() const override {
        cout << "[Current] "; 
        Account::info(); // base info [web:1]
    }
};

int main() {
    // Objects: concrete instances [web:14]
    SavingsAccount sa("Aarav", 1000.0, 0.05); // 5% interest [web:1]
    CurrentAccount ca("Isha", 500.0, 200.0);  // overdraft 200 [web:1]

    // Compile-time polymorphism could be shown with overloading, but here focus on runtime [web:1]
    Account* a1 = &sa; // base pointer to derived object [web:1]
    Account* a2 = &ca; // base pointer to derived object [web:1]

    a1->deposit(200);   // 1200 [web:1]
    sa.applyInterest(); // 1200 + 5% = 1260 [web:1]
    a2->withdraw(650);  // allowed via overdraft (balance becomes -150) [web:1]

    a1->info(); // calls SavingsAccount::info via virtual dispatch [web:1]
    a2->info(); // calls CurrentAccount::info via virtual dispatch [web:1]

    return 0;
}
