1️⃣ Abstraction (WHAT the system does)
Abstract Base Class (Interface):------

#include <iostream>
using namespace std;

class BankAccount {
public:
    virtual void deposit(double amount) = 0;     // WHAT
    virtual bool withdraw(double amount) = 0;    // WHAT
    virtual double getBalance() const = 0;        // WHAT

    virtual ~BankAccount() = default;             // Important for polymorphism
};

class SavingsAccount : public BankAccount {
private:
    double balance;        // 🔒 Encapsulated data
    const double minBalance = 1000.0;

public:
    // Constructor
    explicit SavingsAccount(double initialBalance) : balance(initialBalance) {}

    // Implement abstract functions
    void deposit(double amount) override {
        if (amount > 0) {
            balance += amount;
            cout << "Deposited: " << amount << endl;
        }
    }

    bool withdraw(double amount) override {
        if (amount > 0 && (balance - amount) >= minBalance) {
            balance -= amount;
            cout << "Withdrawn: " << amount << endl;
            return true;
        }
        cout << "Withdrawal denied!" << endl;
        return false;
    }

    double getBalance() const override {
        return balance;
    }
};

int main() {
    BankAccount* account = new SavingsAccount(5000);

    account->deposit(2000);
    account->withdraw(3000);

    cout << "Current Balance: " << account->getBalance() << endl;

    delete account;   // Safe due to virtual destructor
    return 0;
}
Deposited: 2000
Withdrawn: 3000
Current Balance: 4000
