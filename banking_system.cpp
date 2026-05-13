#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <algorithm>

using namespace std;

// ============ TRANSACTION CLASS ============
class Transaction {
private:
    string transactionId;
    string type;      // "DEPOSIT", "WITHDRAWAL", "TRANSFER"
    double amount;
    string date;
    string description;
    string fromAccount;  // For transfers
    string toAccount;    // For transfers
    
public:
    Transaction(string t, double amt, string desc, string from = "", string to = "") {
        type = t;
        amount = amt;
        description = desc;
        fromAccount = from;
        toAccount = to;
        
        // Generate transaction ID
        transactionId = to_string(time(nullptr)) + "_" + to_string(rand() % 10000);
        
        // Get current date/time
        time_t now = time(nullptr);
        date = ctime(&now);
        date.pop_back(); // Remove newline
    }
    
    void display() const {
        cout << "  ┌─────────────────────────────────────────┐\n";
        cout << "  │ ID: " << transactionId << "\n";
        cout << "  │ Type: " << type << "\n";
        cout << "  │ Amount: $" << fixed << setprecision(2) << amount << "\n";
        cout << "  │ Date: " << date << "\n";
        cout << "  │ Description: " << description << "\n";
        if (!fromAccount.empty()) {
            cout << "  │ From: " << fromAccount << "\n";
        }
        if (!toAccount.empty()) {
            cout << "  │ To: " << toAccount << "\n";
        }
        cout << "  └─────────────────────────────────────────┘\n";
    }
    
    string getType() const { return type; }
    double getAmount() const { return amount; }
    string getDate() const { return date; }
};

// ============ ACCOUNT CLASS ============
class Account {
private:
    string accountNumber;
    string accountType;  // "SAVINGS", "CURRENT", "BUSINESS"
    double balance;
    vector<Transaction> transactions;
    static int nextAccountNum;
    
public:
    Account(string type = "SAVINGS") {
        accountType = type;
        balance = 0.0;
        accountNumber = "ACC" + to_string(++nextAccountNum);
    }
    
    string getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }
    string getAccountType() const { return accountType; }
    
    bool deposit(double amount, string description = "Deposit") {
        if (amount <= 0) {
            cout << "❌ Invalid amount! Amount must be positive.\n";
            return false;
        }
        
        balance += amount;
        transactions.push_back(Transaction("DEPOSIT", amount, description));
        cout << "✅ Deposited $" << fixed << setprecision(2) << amount << " successfully!\n";
        cout << "   New balance: $" << balance << "\n";
        return true;
    }
    
    bool withdraw(double amount, string description = "Withdrawal") {
        if (amount <= 0) {
            cout << "❌ Invalid amount! Amount must be positive.\n";
            return false;
        }
        
        if (amount > balance) {
            cout << "❌ Insufficient balance! Available: $" << balance << "\n";
            return false;
        }
        
        balance -= amount;
        transactions.push_back(Transaction("WITHDRAWAL", amount, description));
        cout << "✅ Withdrawn $" << fixed << setprecision(2) << amount << " successfully!\n";
        cout << "   New balance: $" << balance << "\n";
        return true;
    }
    
    void displayInfo() const {
        cout << "\n  ╔════════════════════════════════════════╗\n";
        cout << "  ║          ACCOUNT INFORMATION          ║\n";
        cout << "  ╠════════════════════════════════════════╣\n";
        cout << "  ║  Account Number: " << accountNumber << "\n";
        cout << "  ║  Account Type:   " << accountType << "\n";
        cout << "  ║  Balance:        $" << fixed << setprecision(2) << balance << "\n";
        cout << "  ╚════════════════════════════════════════╝\n";
    }
    
    void showTransactionHistory(int recent = 10) const {
        cout << "\n  ╔════════════════════════════════════════╗\n";
        cout << "  ║        TRANSACTION HISTORY            ║\n";
        cout << "  ╚════════════════════════════════════════╝\n";
        
        if (transactions.empty()) {
            cout << "  📭 No transactions yet.\n";
            return;
        }
        
        int start = max(0, (int)transactions.size() - recent);
        for (int i = transactions.size() - 1; i >= start; i--) {
            transactions[i].display();
            cout << "\n";
        }
    }
    
    bool transferTo(Account& toAccount, double amount) {
        if (amount <= 0) {
            cout << "❌ Invalid amount! Amount must be positive.\n";
            return false;
        }
        
        if (amount > balance) {
            cout << "❌ Insufficient balance! Available: $" << balance << "\n";
            return false;
        }
        
        // Perform transfer
        balance -= amount;
        toAccount.balance += amount;
        
        // Add transaction records
        string desc = "Transfer to " + toAccount.accountNumber;
        transactions.push_back(Transaction("TRANSFER_OUT", amount, desc, accountNumber, toAccount.accountNumber));
        
        desc = "Transfer from " + accountNumber;
        toAccount.transactions.push_back(Transaction("TRANSFER_IN", amount, desc, accountNumber, toAccount.accountNumber));
        
        cout << "✅ Transferred $" << fixed << setprecision(2) << amount << " to account " << toAccount.accountNumber << "\n";
        cout << "   Your new balance: $" << balance << "\n";
        return true;
    }
    
    // Save to file
    void saveToFile(ofstream& file) const {
        file << accountNumber << "\n";
        file << accountType << "\n";
        file << balance << "\n";
        file << transactions.size() << "\n";
        
        // For simplicity, we won't save transaction details fully
        // In a real system, you'd save all transactions
    }
    
    // Load from file
    void loadFromFile(ifstream& file) {
        // Implementation for loading from file
        // Simplified for this example
    }
};

int Account::nextAccountNum = 0;

// ============ CUSTOMER CLASS ============
class Customer {
private:
    string customerId;
    string name;
    string email;
    string phone;
    vector<Account> accounts;
    static int nextCustomerId;
    
public:
    Customer(string n, string e, string p) {
        name = n;
        email = e;
        phone = p;
        customerId = "CUST" + to_string(++nextCustomerId);
    }
    
    string getCustomerId() const { return customerId; }
    string getName() const { return name; }
    
    void addAccount(string accountType = "SAVINGS") {
        Account newAccount(accountType);
        accounts.push_back(newAccount);
        cout << "✅ New " << accountType << " account created!\n";
        cout << "   Account Number: " << newAccount.getAccountNumber() << "\n";
    }
    
    Account* getAccount(string accountNumber) {
        for (auto& account : accounts) {
            if (account.getAccountNumber() == accountNumber) {
                return &account;
            }
        }
        return nullptr;
    }
    
    void displayInfo() const {
        cout << "\n╔══════════════════════════════════════════════╗\n";
        cout << "║           CUSTOMER INFORMATION              ║\n";
        cout << "╠══════════════════════════════════════════════╣\n";
        cout << "║  Customer ID: " << customerId << "\n";
        cout << "║  Name:         " << name << "\n";
        cout << "║  Email:        " << email << "\n";
        cout << "║  Phone:        " << phone << "\n";
        cout << "╚══════════════════════════════════════════════╝\n";
        
        if (accounts.empty()) {
            cout << "\n  📭 No accounts found for this customer.\n";
        } else {
            cout << "\n  Accounts:\n";
            for (const auto& account : accounts) {
                cout << "  ┌─────────────────────────────────────┐\n";
                cout << "  │ " << account.getAccountType() << " Account: " << account.getAccountNumber() << "\n";
                cout << "  │ Balance: $" << fixed << setprecision(2) << account.getBalance() << "\n";
                cout << "  └─────────────────────────────────────┘\n";
            }
        }
    }
    
    void listAccounts() const {
        cout << "\n  📋 YOUR ACCOUNTS:\n";
        for (const auto& account : accounts) {
            cout << "     • " << account.getAccountType() << " - " 
                 << account.getAccountNumber() << " - $"
                 << fixed << setprecision(2) << account.getBalance() << "\n";
        }
    }
    
    bool hasAccount(string accountNumber) const {
        for (const auto& account : accounts) {
            if (account.getAccountNumber() == accountNumber) {
                return true;
            }
        }
        return false;
    }
};

int Customer::nextCustomerId = 0;

// ============ BANKING SYSTEM CLASS ============
class BankingSystem {
private:
    vector<Customer> customers;
    Customer* currentCustomer;
    
public:
    BankingSystem() {
        currentCustomer = nullptr;
    }
    
    void registerCustomer() {
        string name, email, phone;
        
        cout << "\n═══════════════════════════════════════════════\n";
        cout << "           NEW CUSTOMER REGISTRATION\n";
        cout << "═══════════════════════════════════════════════\n";
        
        cout << "Enter Full Name: ";
        cin.ignore();
        getline(cin, name);
        
        cout << "Enter Email: ";
        getline(cin, email);
        
        cout << "Enter Phone: ";
        getline(cin, phone);
        
        Customer newCustomer(name, email, phone);
        
        // Create default savings account
        newCustomer.addAccount("SAVINGS");
        
        customers.push_back(newCustomer);
        
        cout << "\n✅ Registration Successful!\n";
        cout << "   Your Customer ID is: " << newCustomer.getCustomerId() << "\n";
        cout << "   Please save this ID for login.\n";
    }
    
    Customer* login() {
        string customerId;
        
        cout << "\n═══════════════════════════════════════════════\n";
        cout << "                 CUSTOMER LOGIN\n";
        cout << "═══════════════════════════════════════════════\n";
        
        cout << "Enter Customer ID: ";
        cin >> customerId;
        
        for (auto& customer : customers) {
            if (customer.getCustomerId() == customerId) {
                currentCustomer = &customer;
                cout << "\n✅ Login Successful!\n";
                cout << "   Welcome back, " << customer.getName() << "!\n";
                return &customer;
            }
        }
        
        cout << "\n❌ Login Failed! Customer ID not found.\n";
        return nullptr;
    }
    
    void showMainMenu() {
        if (!currentCustomer) {
            cout << "\n❌ No customer logged in!\n";
            return;
        }
        
        int choice;
        while (true) {
            cout << "\n┌─────────────────────────────────────────────────┐\n";
            cout << "│              BANKING DASHBOARD                  │\n";
            cout << "├─────────────────────────────────────────────────┤\n";
            cout << "│  Welcome, " << currentCustomer->getName() << "!                    │\n";
            cout << "├─────────────────────────────────────────────────┤\n";
            cout << "│  1. View Account Information                    │\n";
            cout << "│  2. Create New Account                          │\n";
            cout << "│  3. Deposit Money                               │\n";
            cout << "│  4. Withdraw Money                              │\n";
            cout << "│  5. Transfer Money                              │\n";
            cout << "│  6. View Transaction History                    │\n";
            cout << "│  7. List All My Accounts                        │\n";
            cout << "│  8. Logout                                      │\n";
            cout << "└─────────────────────────────────────────────────┘\n";
            cout << "Enter your choice: ";
            cin >> choice;
            
            switch(choice) {
                case 1: {
                    currentCustomer->displayInfo();
                    break;
                }
                case 2: {
                    int accType;
                    cout << "\n  Account Types:\n";
                    cout << "    1. SAVINGS\n";
                    cout << "    2. CURRENT\n";
                    cout << "    3. BUSINESS\n";
                    cout << "  Choose type: ";
                    cin >> accType;
                    
                    string type;
                    switch(accType) {
                        case 1: type = "SAVINGS"; break;
                        case 2: type = "CURRENT"; break;
                        case 3: type = "BUSINESS"; break;
                        default: type = "SAVINGS";
                    }
                    currentCustomer->addAccount(type);
                    break;
                }
                case 3: {
                    currentCustomer->listAccounts();
                    string accNum;
                    double amount;
                    
                    cout << "\nEnter account number: ";
                    cin >> accNum;
                    cout << "Enter amount to deposit: $";
                    cin >> amount;
                    
                    Account* acc = currentCustomer->getAccount(accNum);
                    if (acc) {
                        acc->deposit(amount);
                    } else {
                        cout << "❌ Account not found!\n";
                    }
                    break;
                }
                case 4: {
                    currentCustomer->listAccounts();
                    string accNum;
                    double amount;
                    
                    cout << "\nEnter account number: ";
                    cin >> accNum;
                    cout << "Enter amount to withdraw: $";
                    cin >> amount;
                    
                    Account* acc = currentCustomer->getAccount(accNum);
                    if (acc) {
                        acc->withdraw(amount);
                    } else {
                        cout << "❌ Account not found!\n";
                    }
                    break;
                }
                case 5: {
                    currentCustomer->listAccounts();
                    string fromAcc, toCustomerId, toAcc;
                    double amount;
                    
                    cout << "\nEnter YOUR account number (from): ";
                    cin >> fromAcc;
                    cout << "Enter recipient's Customer ID: ";
                    cin >> toCustomerId;
                    cout << "Enter recipient's account number: ";
                    cin >> toAcc;
                    cout << "Enter amount to transfer: $";
                    cin >> amount;
                    
                    Account* fromAccount = currentCustomer->getAccount(fromAcc);
                    
                    // Find recipient customer
                    Customer* recipient = nullptr;
                    for (auto& cust : customers) {
                        if (cust.getCustomerId() == toCustomerId) {
                            recipient = &cust;
                            break;
                        }
                    }
                    
                    if (!fromAccount) {
                        cout << "❌ Your account not found!\n";
                    } else if (!recipient) {
                        cout << "❌ Recipient customer not found!\n";
                    } else {
                        Account* toAccount = recipient->getAccount(toAcc);
                        if (!toAccount) {
                            cout << "❌ Recipient account not found!\n";
                        } else {
                            fromAccount->transferTo(*toAccount, amount);
                        }
                    }
                    break;
                }
                case 6: {
                    currentCustomer->listAccounts();
                    string accNum;
                    cout << "\nEnter account number to view history: ";
                    cin >> accNum;
                    
                    Account* acc = currentCustomer->getAccount(accNum);
                    if (acc) {
                        acc->showTransactionHistory();
                    } else {
                        cout << "❌ Account not found!\n";
                    }
                    break;
                }
                case 7: {
                    currentCustomer->listAccounts();
                    break;
                }
                case 8: {
                    cout << "\n👋 Logging out... Goodbye, " << currentCustomer->getName() << "!\n";
                    currentCustomer = nullptr;
                    return;
                }
                default:
                    cout << "\n❌ Invalid choice! Please try again.\n";
            }
        }
    }
    
    void run() {
        int choice;
        
        cout << "\n╔══════════════════════════════════════════════════════╗\n";
        cout << "║                 BANKING SYSTEM                       ║\n";
        cout << "║           Customer & Account Management              ║\n";
        cout << "╚══════════════════════════════════════════════════════╝\n";
        
        while (true) {
            cout << "\n┌─────────────────────────────────────────────────┐\n";
            cout << "│                   MAIN MENU                      │\n";
            cout << "├─────────────────────────────────────────────────┤\n";
            cout << "│  1. Register New Customer                       │\n";
            cout << "│  2. Login                                       │\n";
            cout << "│  3. Exit                                        │\n";
            cout << "└─────────────────────────────────────────────────┘\n";
            cout << "Enter your choice: ";
            cin >> choice;
            
            switch(choice) {
                case 1:
                    registerCustomer();
                    break;
                case 2:
                    if (login()) {
                        showMainMenu();
                    }
                    break;
                case 3:
                    cout << "\n👋 Thank you for using our Banking System!\n";
                    cout << "   Have a great day!\n\n";
                    return;
                default:
                    cout << "\n❌ Invalid choice! Please try again.\n";
            }
        }
    }
};

// ============ MAIN FUNCTION ============
int main() {
    srand(time(nullptr));
    
    BankingSystem bank;
    bank.run();
    
    return 0;
}