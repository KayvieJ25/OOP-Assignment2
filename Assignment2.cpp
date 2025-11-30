#include <iostream>
#include <iomanip>
using namespace std;

class Account {
protected:
    // We made balance "protected" so that
    // (SavingsAccount and ChequingAccount) can use it directly if needed.
    double balance;

public:
    // The parameter type is double because money can have cents/decimals.
    Account(double initialBalance) {
        if (initialBalance >= 0.0) {
            balance = initialBalance;
        } else {
            balance = 0.0;
            cout << "Initial balance was invalid, so we set the balance to 0.00" << endl;
        }
    }

    // This function adds money to the account (just as if your at the bank making a deposit).
    virtual bool credit(double amount) {
        if (amount > 0.0) {
            balance += amount;
            return true;
        } else {
            cout << "Here the credit amount must be positive." << endl;
            return false;
        }
    }

    // This function removes money from the account (just like if your doing a withdrawal).
    virtual bool debit(double amount) {
        // First check that the amount is not zero or negative, 
        // Then check that there is enough money in the account and  if everything is ok, subtract the amount from balance.
        if (amount <= 0.0) {
            cout << "The debit amount must be positive." << endl;
            return false;
        }

        if (amount > balance) {
            cout << "Debit amount exceeds account balance." << endl;
            return false;
        }

        
        balance -= amount;
        return true;
    }

    //we will be able to view the balance from outside of the class.
    double getBalance() const {
        return balance;
    }
};

// SavingsAccount

class SavingsAccount : public Account {
private:
    // This is the interest rate in percentage form for example: 4 means there is 4% interest.
    double interestRate;

public:
    // SavingsAccount send the starting balance to the Account that stores the interest 
   // rate.
    SavingsAccount(double initialBalance, double rate)
        : Account(initialBalance) {
        interestRate = rate;
    }

    // We then  calculates how much interest is earned based on the current balance and the interest rate.
    double calculateInterest() const {
        return balance * (interestRate / 100.0);
    }
};

// ChequingAccount

class ChequingAccount : public Account {
private:
    // This is the fee we charge every time a withdrawal is successful, can also be referred to as 
    //the transaction fee. // If the fee is bigger than what is left,
                // we just set the balance to 0.
    double transactionFee;

    void chargeFee() {
        if (transactionFee > 0.0) {
            if (transactionFee <= balance) {
                balance -= transactionFee;
            } else {
                balance = 0.0;
            }
            cout << "Transaction fee of $" << fixed << setprecision(2)
                 << transactionFee << " charged." << endl;
        }
    }

public:

    ChequingAccount(double initialBalance, double fee)
        : Account(initialBalance) {
        transactionFee = fee;
    }

    // The  ChequingAccount needs extra behaviour so we override ita and: it must also subtract the fee.
    bool debit(double amount) override {
        cout << "\nTrying to withdraw $" << fixed << setprecision(2)
             << amount << " from ChequingAccount..." << endl;

        // First, we use the original debit logic from the Account class
        // to check if we can actually take out this amount.
        bool ok = Account::debit(amount);

        if (ok) {
            // Only charge the fee if the withdrawal really worked.
            chargeFee();
            return true;
        } else {
            cout << "Withdrawal failed. No fee charged." << endl;
            return false;
        }
    }
};

// =============================
// Test Program (main)
// =============================
int main() {
    // This makes all money show with 2 decimal places, e.g. 5000.00
    cout << fixed << setprecision(2);

    // 1. Create one SavingsAccount and one ChequingAccount.
    // These starting values are just examples to test the code.
    SavingsAccount savings(5000.0, 4.0);     // $5000 at 4% interest
    ChequingAccount chequing(2000.0, 50.0);  // $2000 with $50 fee

    cout << "============================" << endl;
    cout << "      ACCOUNT TESTER        " << endl;
    cout << "============================\n" << endl;

    // Show the starting balances so we know where we are beginning.
    cout << "Starting balances:" << endl;
    cout << "Savings:  $" << savings.getBalance() << endl;
    cout << "Chequing: $" << chequing.getBalance() << endl;

    // 2. Test the SavingsAccount interest calculation.
    cout << "\n--- SavingsAccount Test ---" << endl;
    double interest = savings.calculateInterest();
    cout << "Interest earned at 4%: $" << interest << endl;

    // Now we add the interest to the savings account using credit().
    bool credited = savings.credit(interest);
    if (credited) {
        cout << "New savings balance after adding interest: $"
             << savings.getBalance() << endl;
    }

    // 3. Test a successful ChequingAccount withdrawal + fee.
    cout << "\n--- ChequingAccount Test (successful) ---" << endl;
    bool debited = chequing.debit(500.0); // should succeed and charge the fee
    if (debited) {
        cout << "Chequing balance after withdrawing $500.00 and fee: $"
             << chequing.getBalance() << endl;
    }

    // 4. Test a failed ChequingAccount withdrawal (no fee for this one).
    cout << "\n--- ChequingAccount Test (failed) ---" << endl;
    double before = chequing.getBalance();
    bool debitedTooMuch = chequing.debit(10000.0); // deliberately too much
    if (!debitedTooMuch) {
        cout << "Tried to withdraw $10000.00 but only had $"
             << before << " in the account." << endl;
        cout << "Chequing balance is still: $" << chequing.getBalance() << endl;
    }

    cout << "\nAll tests finished." << endl;
    return 0;
}