# Banking-and-Shopping-Cart-System
A C++ console-based application that integrates banking and shopping cart management. It allows users to create bank accounts, deposit and withdraw money, check balances, manage shopping carts, and make purchases through password-verified billing using a friend function.
# Banking and Shopping Cart Management System (C++)

## Project Overview
A console-based C++ application integrating banking operations with an online shopping cart. Customers can create accounts, deposit and withdraw money, check balances, add products to a cart, and make purchases through password-verified billing.

## Objectives
- Apply Object-Oriented Programming concepts.
- Implement banking operations using classes.
- Manage shopping products using structures and arrays.
- Implement password authentication.
- Demonstrate friend functions and encapsulation.
- Perform payment validation and balance deduction.

## Features

### Banking Module
- Customer account creation.
- Deposit and withdrawal.
- Password verification.
- Balance enquiry.
- Customer details display.
- Insufficient balance validation.

### Shopping Module
- Add products to cart.
- View cart and calculate total.
- Delete products.
- Reduce product quantities.
- Support up to 20 different products.
- Case-insensitive product searching.

### Billing Module
- Password verification.
- Bank balance validation.
- Automatic payment deduction.
- Cart clearing after successful payment.

## Technologies Used
- Programming Language: C++
- Compiler: GCC / MinGW
- IDE: VS Code / Code::Blocks
- Standard: C++11

## OOP Concepts
- Classes and Objects
- Encapsulation
- Data Hiding
- Constructors
- Structures
- Friend Functions
- References
- Arrays of Structures
- Scope Resolution Operator
- `this` Pointer
- Loops and Conditional Statements

## Classes and Structures

**Bank Class:** Manages account information, deposits, withdrawals, balance enquiries, and authentication.

**Shopping Class:** Manages product details, cart operations, quantity updates, and total calculations.

**Address Structure:** Stores customer address information.

**Product Structure:** Stores product name, price, and quantity.

**billing() Friend Function:** Connects the Bank and Shopping classes to process payments securely within this educational application.

## Execution
Compile:

```bash
g++ -std=c++11 Banking_Shopping_System.cpp -o banking
```

Run:

```bash
./banking
```

On Windows:

```bash
banking.exe
```

## Sample Transaction

Opening balance: ₹5,000

| Product | Price | Quantity | Total |
|---|---:|---:|---:|
| Shampoo | ₹200 | 2 | ₹400 |
| Soap | ₹50 | 5 | ₹250 |
| **Cart total** | | | **₹650** |

After successful billing:

- Amount deducted: ₹650
- Remaining balance: ₹4,350
- Shopping cart: Empty

## Test Scenarios
1. Successful account creation.
2. Deposit with correct password.
3. Withdrawal with insufficient balance.
4. Incorrect password authentication.
5. Add and remove shopping products.
6. Update product quantities.
7. Billing with sufficient balance.
8. Billing with insufficient balance.
9. Billing with incorrect password.
10. Verify cart clearing after successful payment.

## Limitations
- Data is not permanently stored.
- Passwords are stored as plain text in memory.
- Uses floating-point values for money.
- Shopping cart has a fixed capacity of 20 products.
- No real banking or payment gateway integration.

## Future Enhancements
- File handling or database integration.
- Secure password hashing.
- Transaction history.
- Dynamic product storage using vectors.
- Product inventory management.
- Improved input validation.
- Automated unit testing.

## Learning Outcomes
This project demonstrates practical C++ programming, OOP design, data management, input validation, and transaction processing.

## Author
**Name:** Priyanka Yeluguri  
**Project:** Banking and Shopping Cart Management System  
**Technology:** C++ and Object-Oriented Programming
