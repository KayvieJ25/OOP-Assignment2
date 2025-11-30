Assignment 2 – Bank Accounts with Inheritance

This repository contains our solution for Assignment 2 in our
Introduction to Object-Oriented Programming course.

In this assignment we created a simple bank system using inheritance, starting with a main Account class that stores an account balance and handles basic deposits and withdrawals, then building two specialized account types from it. Our SavingsAccount inherits from Account and adds an interest rate plus a function to calculate how much interest is earned based on the current balance. Our ChequingAccount also inherits from Account but adds a transaction fee and overrides the debit function so that a fee is only charged when a withdrawal is successful (and no fee is taken if there isn’t enough money). In main(), we test everything by creating one savings and one chequing account, calculating and crediting interest, and performing both successful and failed withdrawals to show how the balance and fees are handled.

---

Group Members

- Kayvian Johnson – ID: 2401010516
- Tashecca Mullings – ID: 2401010139
- Kyle Whitbly – ID: 2401010579

Files in this Project

 `Assignment2.cpp`
  Assignment2.exe
  This is our main C++ source file with all the classes and the `main()` test program.

1. Account
   - This is the main (base) class.
   - It stores the `balance` and has the common functions `credit`, `debit`, and `getBalance`.

2. SavingsAccount   
   - This class inherits from `Account`.
   - It adds an `interestRate` and a `calculateInterest()` function so we can work out how much interest is earned on the current balance.

3. ChequingAccount
   - This class also inherits from `Account`.
   - It adds a `transactionFee` and overrides `debit()` so that a fee is charged only when a withdrawal is successful.
