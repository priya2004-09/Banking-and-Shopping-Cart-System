#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cctype>
using namespace std;

struct Address {
    string houseNo, street, city, state;
    int pincode{};
};

struct Product {
    string name;
    float price{};
    int quantity{};
};

class Bank;
class Shopping;
void billing(Shopping &shop, Bank &bank, const string &pass);

// Reads a complete line, including spaces.
string readLine(const string &prompt) {
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}

int readInt(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

float readPositiveAmount(const string &prompt) {
    float value;
    while (true) {
        cout << prompt;
        if (cin >> value && value > 0.0f) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Please enter a valid amount greater than zero.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string lowerCase(string value) {
    for (char &ch : value)
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    return value;
}

class Bank {
private:
    int accountNo;
    float balance;
    string name;
    string password;
    Address address;
    string email;

    bool verifyPassword(const string &pass) const {
        return pass == password;
    }

    friend void billing(Shopping &shop, Bank &bank, const string &pass);

public:
    Bank(int accNo, float openingBalance, const string &customerName,
         const string &pwd, const Address &customerAddress, const string &customerEmail)
        : accountNo(accNo), balance(openingBalance), name(customerName),
          password(pwd), address(customerAddress), email(customerEmail) {}

    void deposit() {
        string pass = readLine("Enter account password: ");
        if (!verifyPassword(pass)) {
            cout << "Incorrect password. Deposit cancelled.\n";
            return;
        }
        float amount = readPositiveAmount("Enter amount to deposit: Rs. ");
        balance += amount;
        cout << "Deposit successful. Updated balance: Rs. "
             << fixed << setprecision(2) << balance << "\n";
    }

    void withdraw() {
        string pass = readLine("Enter account password: ");
        if (!verifyPassword(pass)) {
            cout << "Incorrect password. Withdrawal cancelled.\n";
            return;
        }
        float amount = readPositiveAmount("Enter amount to withdraw: Rs. ");
        if (amount > balance) {
            cout << "Insufficient bank balance.\n";
            return;
        }
        balance -= amount;
        cout << "Withdrawal successful. Updated balance: Rs. "
             << fixed << setprecision(2) << balance << "\n";
    }

    void balEnq() const {
        string pass = readLine("Enter account password: ");
        if (!verifyPassword(pass)) {
            cout << "Incorrect password. Balance enquiry denied.\n";
            return;
        }
        cout << "Current bank balance: Rs. "
             << fixed << setprecision(2) << balance << "\n";
    }

    void displayAccountDetails() const {
        cout << "\n--- Account Details ---\n"
             << "Customer name : " << name << "\n"
             << "Account number: " << accountNo << "\n"
             << "Email         : " << email << "\n"
             << "Address       : " << address.houseNo << ", " << address.street
             << ", " << address.city << ", " << address.state
             << " - " << address.pincode << "\n";
    }

    void menu(Shopping &shop);
};

class Shopping {
private:
    friend void billing(Shopping &shop, Bank &bank, const string &pass);

    Product products[20];
    int totalItems;
    float totalAmount;

    int findProduct(const string &productName) const {
        for (int i = 0; i < totalItems; ++i) {
            if (lowerCase(products[i].name) == lowerCase(productName))
                return i;
        }
        return -1;
    }

    void calculateTotal() {
        totalAmount = 0.0f;
        for (int i = 0; i < totalItems; ++i)
            totalAmount += products[i].price * products[i].quantity;
    }

public:
    Shopping() : totalItems(0), totalAmount(0.0f) {}

    void addToCart() {
        if (totalItems == 20) {
            cout << "Cart is full. Maximum 20 different products are allowed.\n";
            return;
        }

        string productName = readLine("Enter product name: ");
        if (productName.empty()) {
            cout << "Product name cannot be empty.\n";
            return;
        }

        float price = readPositiveAmount("Enter product price: Rs. ");
        int quantity;
        do {
            quantity = readInt("Enter quantity: ");
            if (quantity <= 0) cout << "Quantity must be greater than zero.\n";
        } while (quantity <= 0);

        int index = findProduct(productName);
        if (index != -1) {
            // Keep one cart entry per product; reject conflicting prices.
            if (products[index].price != price) {
                cout << "This product is already in the cart with a different price.\n";
                return;
            }
            products[index].quantity += quantity;
        } else {
            products[totalItems].name = productName;
            products[totalItems].price = price;
            products[totalItems].quantity = quantity;
            ++totalItems;
        }
        calculateTotal();
        cout << "Product added successfully.\n";
    }

    void viewCart() const {
        if (totalItems == 0) {
            cout << "Your shopping cart is empty.\n";
            return;
        }

        cout << "\n---------------------- SHOPPING CART ----------------------\n";
        cout << left << setw(5) << "No." << setw(22) << "Product"
             << right << setw(12) << "Price" << setw(12) << "Quantity"
             << setw(14) << "Subtotal\n";
        cout << string(65, '-') << "\n";
        for (int i = 0; i < totalItems; ++i) {
            float subtotal = products[i].price * products[i].quantity;
            cout << left << setw(5) << i + 1 << setw(22) << products[i].name
                 << right << setw(12) << fixed << setprecision(2) << products[i].price
                 << setw(12) << products[i].quantity << setw(14) << subtotal << "\n";
        }
        cout << string(65, '-') << "\n"
             << "Total amount: Rs. " << fixed << setprecision(2) << totalAmount << "\n";
    }

    void deleteItem() {
        if (totalItems == 0) {
            cout << "Your shopping cart is empty.\n";
            return;
        }
        string productName = readLine("Enter product name to delete/update: ");
        int index = findProduct(productName);
        if (index == -1) {
            cout << "Product not found in the cart.\n";
            return;
        }

        cout << "1. Reduce quantity\n2. Remove product completely\n";
        int choice = readInt("Enter choice: ");
        if (choice == 1) {
            int quantity;
            do {
                quantity = readInt("Enter quantity to remove: ");
                if (quantity <= 0) cout << "Enter a quantity greater than zero.\n";
            } while (quantity <= 0);

            if (quantity >= products[index].quantity) {
                for (int i = index; i < totalItems - 1; ++i)
                    products[i] = products[i + 1];
                --totalItems;
                cout << "Product removed because its quantity reached zero.\n";
            } else {
                products[index].quantity -= quantity;
                cout << "Product quantity updated successfully.\n";
            }
        } else if (choice == 2) {
            for (int i = index; i < totalItems - 1; ++i)
                products[i] = products[i + 1];
            --totalItems;
            cout << "Product deleted successfully.\n";
        } else {
            cout << "Invalid choice. No changes made.\n";
            return;
        }
        calculateTotal();
    }

    void clearCart() {
        totalItems = 0;
        totalAmount = 0.0f;
    }

    void menu(Bank &bank) {
        int choice;
        do {
            cout << "\n========== SHOPPING MENU ==========\n"
                 << "1. Add to Cart\n"
                 << "2. View Cart\n"
                 << "3. Delete / Reduce Product Quantity\n"
                 << "4. Billing\n"
                 << "5. Return to Bank Menu\n";
            choice = readInt("Enter your choice: ");
            switch (choice) {
                case 1: addToCart(); break;
                case 2: viewCart(); break;
                case 3: deleteItem(); break;
                case 4: {
                    if (totalItems == 0) {
                        cout << "Your cart is empty. Add products before billing.\n";
                        break;
                    }
                    viewCart();
                    string pass = readLine("Enter bank account password for payment: ");
                    billing(*this, bank, pass);
                    break;
                }
                case 5: cout << "Returning to bank menu...\n"; break;
                default: cout << "Invalid choice. Please try again.\n";
            }
        } while (choice != 5);
    }
};

// Friend function: can access private members of both classes.
void billing(Shopping &shop, Bank &bank, const string &pass) {
    if (shop.totalItems == 0 || shop.totalAmount <= 0.0f) {
        cout << "Cart is empty. Billing cannot be completed.\n";
        return;
    }
    if (!bank.verifyPassword(pass)) {
        cout << "Incorrect password. Payment rejected.\n";
        return;
    }
    if (shop.totalAmount > bank.balance) {
        cout << "Insufficient bank balance. Payment failed.\n"
             << "Cart total: Rs. " << fixed << setprecision(2) << shop.totalAmount
             << " | Available balance: Rs. " << bank.balance << "\n";
        return;
    }

    bank.balance -= shop.totalAmount;
    cout << "\n========== PAYMENT SUCCESSFUL ==========\n"
         << "Amount deducted : Rs. " << fixed << setprecision(2) << shop.totalAmount << "\n"
         << "Remaining balance: Rs. " << bank.balance << "\n";
    shop.clearCart();
    cout << "Your cart is now empty. Thank you for shopping!\n";
}

void Bank::menu(Shopping &shop) {
    int choice;
    do {
        cout << "\n============= BANK MENU =============\n"
             << "1. Deposit\n"
             << "2. Withdraw\n"
             << "3. Balance Enquiry\n"
             << "4. Proceed to Shopping\n"
             << "5. Display Account Details\n"
             << "6. Exit\n";
        choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1: deposit(); break;
            case 2: withdraw(); break;
            case 3: balEnq(); break;
            case 4: shop.menu(*this); break;
            case 5: displayAccountDetails(); break;
            case 6: cout << "Thank you for using the Banking and Shopping System.\n"; break;
            default: cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 6);
}

int main() {
    cout << "===============================================\n"
         << "     BANKING AND SHOPPING CART MANAGEMENT      \n"
         << "===============================================\n"
         << "Create your customer account\n\n";

    string customerName = readLine("Enter customer name: ");
    int accountNo;
    do {
        accountNo = readInt("Create account number: ");
        if (accountNo <= 0) cout << "Account number must be positive.\n";
    } while (accountNo <= 0);

    string email = readLine("Enter email address: ");
    Address customerAddress;
    customerAddress.houseNo = readLine("Enter house number: ");
    customerAddress.street = readLine("Enter street: ");
    customerAddress.city = readLine("Enter city: ");
    customerAddress.state = readLine("Enter state: ");
    do {
        customerAddress.pincode = readInt("Enter 6-digit pincode: ");
        if (customerAddress.pincode < 100000 || customerAddress.pincode > 999999)
            cout << "Please enter a valid 6-digit pincode.\n";
    } while (customerAddress.pincode < 100000 || customerAddress.pincode > 999999);

    string password;
    do {
        password = readLine("Create account password (minimum 4 characters): ");
        if (password.length() < 4) cout << "Password must contain at least 4 characters.\n";
    } while (password.length() < 4);

    float openingBalance;
    while (true) {
        cout << "Enter opening balance (Rs. 0 or more): ";
        if (cin >> openingBalance && openingBalance >= 0.0f) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
        cout << "Please enter a valid non-negative balance.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    Bank customer(accountNo, openingBalance, customerName, password,
                 customerAddress, email);
    Shopping cart;

    cout << "\nAccount created successfully! You can now use the system.\n";
    customer.menu(cart);
    return 0;
}