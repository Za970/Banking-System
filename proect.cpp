#include <iostream>
#include <string>

using namespace std;

// --------------------> BASE CLASSES <--------------------
class Person {
protected:
    string name;
    string address;
    string phone;
    string email;

public:
    Person(string n, string a, string p, string e){
        name = n;
        address = a;
        phone = p;
        email = e;
    }

    virtual ~Person() {}

    virtual void displayInfo() {
        cout << "Name: " << name << endl;
        cout << "Address: " << address << endl;
        cout << "Phone: " << phone << endl;
        cout << "Email: " << email << endl;
    }

    string getName() {
        return name;
    }
    string getAddress() { 
        return address;
    }
    string getPhone() {
        return phone;
    }
    string getEmail() {
        return email;
    }

    void setAddress(string a) {
        address = a; 
    }
    void setPhone(string p) {
        phone = p;
    }
    void setEmail(string e) { 
        email = e;
    }
};

class Transaction {
private:
    string type;
    double amount;
    double balanceAfter;

public:
    Transaction(string t, double a, double b) {
        type = t;
        amount=a;
        balanceAfter=b;
    }

    void display() {
        cout << "  Type: " << type << endl;
        cout << "  Amount: " << amount << endl;
        cout << "  After balance : " << balanceAfter << endl;
        cout << "  --------------------" << endl;
    }
};

// ---------------------------> ACCOUNT CLASS <--------------------------
class Account {
protected:
    string accountNumber;
    string accountHolderName;
    double balance;
    Transaction* transactions[100];
    int transactionCount;

public:
    Account(string accNum, string holder, double bal = 0.0){
        accountNumber=accNum;
        accountHolderName = holder;
        balance=bal;
        transactionCount = 0.0;
    }

    virtual ~Account() {
        for (int i = 0; i < transactionCount; i++) {
            delete transactions[i];
        }
    }

    virtual bool deposit(double amount) {
        if (amount <= 0) {
            cout << "Invalid deposit amount!" << endl;
            return false;
        }
        balance += amount;

        transactions[transactionCount++] = new Transaction("DEPOSIT", amount, balance);

        cout << "Deposit successful! New balance: " << balance << endl;
        return true;
    }

    virtual bool withdraw(double amount) {
        if (amount <= 0) {
            cout << "Invalid withdraw amount" << endl;
            return false;
        }
        if (amount > balance) {
            cout << "Low funds" << endl;
            return false;
        }
        balance -= amount;
        
        transactions[transactionCount++] = new Transaction("WITHDRAWAL", amount, balance);

        cout << "Withdrawal successful. Remaining balance: " << balance << endl;
        
        return true;
    }

    virtual void displayInfo() {
        cout << "\n-----------------------------" << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Holder: " << accountHolderName << endl;
        cout << "Balance:  " << balance << endl;
        cout << "-------------------------------" << endl;
    }

    void displayTransactions() {
        cout << "\nTransaction History for Account: " << accountNumber << endl;
        cout << "-----------------------------------" << endl;

        if (transactionCount == 0) {
            cout << "Not transection found." << endl;
            return;
        }

        for (int i = 0; i < transactionCount; i++) {
            cout << "Transection : " << (i + 1) << endl;
            transactions[i]->display();
        }
    }

    string getAccountNumber() { 
        return accountNumber;
    }
    string getAccountHolderName() {
        return accountHolderName; 
    }
    double getBalance() {
        return balance; 
    }

    bool transfer(Account* toAccount, double amount) {
        if (amount <= 0) {
            cout << "Invalid transfer amount" << endl;
            
            return false;
        }
        if (amount > balance) {
            
            cout << "Insufficient funds for transfer" << endl;
            
            return false;
        }

        this->balance -= amount;
        toAccount->balance += amount;

        transactions[transactionCount++] = new Transaction("TRANSFER TO " + toAccount->getAccountNumber(), amount, balance);
        
        toAccount->transactions[toAccount->transactionCount++] = new Transaction("TRANSFER FROM " + accountNumber, amount,toAccount->balance);

        cout << "Transfer successful" << endl;
        cout << "From Account Balance:  " << balance << endl;
        cout << "To Account Balance:  " << toAccount->balance << endl;

        return true;
    }
};


//  -------------> DERIVED ACCOUNT CLASSES <------------------

class SavingsAccount : public Account {
private:
    double interestRate;
    double minimumBalance;

public:
    SavingsAccount(string accNum, string holder, double bal = 0.0): Account(accNum, holder, bal) {
        interestRate = 3.5;
        minimumBalance = 100.0;
    }

    bool withdraw(double amount) override {
        if (amount <= 0) {
            
            cout << "Invalid withdraw amount" << endl;
            
            return false;
        }
        if (amount > balance) {
            
            cout << "Insufficient funds" << endl;
            
            return false;
        }
        if ((balance - amount) < minimumBalance) {
            
            cout << "Withdrawal denied! Minimum balance of "<< minimumBalance << " must be maintained." << endl;
            return false;
        }
        return Account::withdraw(amount);
    }

    void displayInfo() override {
        Account::displayInfo();
        cout << "Account Type: Savings Account" << endl;
        cout << "Interest Rate: " << interestRate << "%" << endl;
        cout << "Minimum Balance Required: " << minimumBalance << endl;
    }

    void applyInterest() {
        double interest = balance * (interestRate / 100);
        balance += interest;
        transactions[transactionCount++] = new Transaction("INTEREST", interest, balance);
        cout << "Interest applied: " << interest << endl;
        cout << "New balance: " << balance << endl;
    }
};

class CurrentAccount : public Account {
private:
    double overdraftLimit;

public:
    CurrentAccount(string accNum, string holder, double bal = 0.0) : Account(accNum, holder, bal){
        overdraftLimit=1000.0;
    }

    bool withdraw(double amount) override {
        if (amount <= 0) {
            cout << "Invalid withdraw amount" << endl;
            return false;
        }
        if (amount > (balance + overdraftLimit)) {
            
            cout << "Withdrawal denied. Exceeds overdraft limit." << endl;
            return false;
        }

        balance -= amount;
        transactions[transactionCount++] = new Transaction("WITHDRAWAL", amount, balance);
        
        cout << "Withdrawal successful. Remaining balance:  " << balance << endl;

        if (balance < 0) {
            cout << "<---Warning--> Account is overdrawn by " << (-balance) << endl;
        }

        return true;
    }

    void displayInfo() override {
        Account::displayInfo();
        cout << "Account Type: Current Account" << endl;
        cout << "Overdraft Limit:  " << overdraftLimit << endl;
    }
};

// ---------------------> BANK CLASS <------------------->

class BankCustomer : public Person {
private:
    Account* accounts[10];
    int accountCount;

public:
    BankCustomer(string n, string a, string p, string e) : Person(n, a, p, e){
        accountCount = 0;
    }

    ~BankCustomer() {
        for (int i = 0; i < accountCount; i++) {
            delete accounts[i];
        }
    }

    void addAccount(Account* acc) {
        if (accountCount < 10) {
            accounts[accountCount++] = acc;
            cout << "Account added successfully" << endl;
        }
        else {
            cout << "Maximum account limit reached" << endl;
        }
    }

    void displayInfo() override {
        cout << "\n------------------------------------" << endl;
        cout << "CUSTOMER INFORMATION" << endl;
        Person::displayInfo();
        cout << "Number of Accounts: " << accountCount << endl;

        if (accountCount > 0) {
            cout << "Accounts:" << endl;
            for (int i = 0; i < accountCount; i++) {
                accounts[i]->displayInfo();
            }
        }
    }

    Account* getAccount(string accNum) {
        for (int i = 0; i < accountCount; i++) {
            if (accounts[i]->getAccountNumber() == accNum) {

                return accounts[i];
            }
        }
        return nullptr;
    }

    Account** getAllAccounts() { 
        return accounts; 
    }
    int getAccountCount() { 
        return accountCount; 
    }
};

// ===================== BANK MANAGEMENT SYSTEM =====================
class BankManagementSystem {
private:
    BankCustomer* customers[100];
    int customerCount;
    int accountCounter;

public:
    BankManagementSystem() {
        customerCount = 0;
        accountCounter = 1000;
    }

    ~BankManagementSystem() {
        for (int i = 0; i < customerCount; i++) {
            delete customers[i];
        }
    }

    void addCustomer() {
        if (customerCount >= 100) {
            cout << "Bank at maximum capacity!" << endl;
            return;
        }

        string name, address, phone, email;

        cout << "\n-----------------------------" << endl;
        cout << "ADD NEW CUSTOMER" << endl;
        cout << "-------------------------------" << endl;

        cout << "Enter Full Name: ";
        getline(cin, name);

        cout << "Enter Address: ";
        getline(cin, address);

        cout << "Enter Phone: ";
        getline(cin, phone);

        cout << "Enter Email: ";
        getline(cin, email);

        customers[customerCount++] = new BankCustomer(name, address, phone, email);
        cout << "Customer added successfully" << endl;
    }

    BankCustomer* findCustomer(string name) {
        for (int i = 0; i < customerCount; i++) {
            if (customers[i]->getName() == name) {
                return customers[i];
            }
        }
        return nullptr;
    }

    Account* findAccount(string accNum) {
        for (int i = 0; i < customerCount; i++) {
            Account* acc = customers[i]->getAccount(accNum);
            if (acc != nullptr) {
                return acc;
            }
        }
        return nullptr;
    }

    void createAccount() {
        if (customerCount == 0) {
            cout << "No customers found. Add a customer first." << endl;
            return;
        }

        string costName;
        cout << "Enter Customer Name: ";
        getline(cin, costName);

        BankCustomer* customer = findCustomer(costName);
        if (customer == nullptr) {
            cout << "Customer not found!" << endl;
            return;
        }

        int choice;
        cout << "\nSelect Account Type:" << endl;
        cout << "1. Savings Account" << endl;
        cout << "2. Current Account" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        double initialDeposit;
        cout << "Enter Initial Deposit:  ";
        cin >> initialDeposit;
        cin.ignore();

        string accNum = "ACC" + to_string(accountCounter++);
        Account* newAccount = nullptr;

        if (choice == 1) {
            newAccount = new SavingsAccount(accNum, costName, initialDeposit);
        }
        else if (choice == 2) {
            newAccount = new CurrentAccount(accNum, costName, initialDeposit);
        }
        else {
            cout << "Invalid choice" << endl;
            return;
        }

        customer->addAccount(newAccount);
    }

    void deposit() {
        string accNum;
        cout << "Enter Account Number: ";
        getline(cin, accNum);

        Account* account = findAccount(accNum);
        if (account == nullptr) {
            cout << "Account not found" << endl;
            return;
        }

        double amount;
        cout << "Enter deposit amount: $";
        cin >> amount;
        cin.ignore();

        account->deposit(amount);
    }

    void withdraw() {
        string accNum;
        cout << "Enter Account Number: ";
        getline(cin, accNum);

        Account* account = findAccount(accNum);
        if (account == nullptr) {
            cout << "Account not found!" << endl;
            return;
        }

        double amount;
        cout << "Enter withdrawal amount: $";
        cin >> amount;
        cin.ignore();

        account->withdraw(amount);
    }

    void transfer() {
        string fromAcc, toAcc;
        cout << "Enter From Account Number: ";
        getline(cin, fromAcc);

        Account* fromAccount = findAccount(fromAcc);
        if (fromAccount == nullptr) {
            cout << "From Account not found" << endl;
            return;
        }

        cout << "Enter To Account Number: ";
        getline(cin, toAcc);

        Account* toAccount = findAccount(toAcc);
        if (toAccount == nullptr) {
            cout << "To Account not found" << endl;
            return;
        }

        double amount;
        cout << "Enter transfer amount: ";
        cin >> amount;
        cin.ignore();

        fromAccount->transfer(toAccount, amount);
    }

    void viewAccount() {
        string accNum;
        cout << "Enter Account Number: ";
        getline(cin, accNum);

        Account* account = findAccount(accNum);
        if (account == nullptr) {
            cout << "Account not found " << endl;
            return;
        }

        account->displayInfo();
    }

    void viewCustomer() {
        string name;
        cout << "Enter Customer Name: ";
        getline(cin, name);

        BankCustomer* customer = findCustomer(name);
        if (customer == nullptr) {
            cout << "Customer not found" << endl;
            return;
        }

        customer->displayInfo();
    }

    void applyInterest() {
        string accNum;
        cout << "Enter Savings Account Number: ";
        getline(cin, accNum);

        Account* account = findAccount(accNum);
        if (account == nullptr) {
            cout << "Account not found" << endl;
            return;
        }

        SavingsAccount* savingsAcc = dynamic_cast<SavingsAccount*>(account);

        if (savingsAcc == nullptr) {
            cout << "This is not a savings account!" << endl;
            return;
        }

        savingsAcc->applyInterest();
    }

    void displayAllCustomers() {
        if (customerCount == 0) {
            cout << "No customers found" << endl;
            return;
        }

        cout << "\n-----------------------------" << endl;
        cout << "ALL CUSTOMERS " << customerCount << " customers." << endl;
        cout << "-------------------------------" << endl;

        for (int i = 0; i < customerCount; i++) {
            cout << "\nCustomer " << (i + 1) << ":" << endl;
            customers[i]->displayInfo();
        }
    }

    void displayAllAccounts() {
        int totalAccounts = 0;

        cout << "\n-----------------------------" << endl;
        cout << "ALL ACCOUNTS" << endl;
        cout << "-------------------------------" << endl;

        for (int i = 0; i < customerCount; i++) {
            BankCustomer* customer = customers[i];
            Account** accounts = customer->getAllAccounts();
            int accCount = customer->getAccountCount();

            for (int j = 0; j < accCount; j++) {
                accounts[j]->displayInfo();
                totalAccounts++;
            }
        }

        if (totalAccounts == 0) {
            cout << "No accounts found" << endl;
        }
        else {
            cout << "Total Accounts: " << totalAccounts << endl;
        }
    }

    void displayBankInfo() {
        cout << "\n-----------------------------" << endl;
        cout << "BANK INFORMATION" << endl;
        cout << "-------------------------------" << endl;
        cout << "Total Customers: " << customerCount << endl;

        int totalAccounts = 0;
        double totalBalance = 0.0;

        for (int i = 0; i < customerCount; i++) {
            BankCustomer* customer = customers[i];
            Account** accounts = customer->getAllAccounts();
            int accCount = customer->getAccountCount();
            totalAccounts += accCount;

            for (int j = 0; j < accCount; j++) {
                totalBalance += accounts[j]->getBalance();
            }
        }

        cout << "Total Accounts: " << totalAccounts << endl;
        cout << "Total Bank Balance: " << totalBalance << endl;
    }

    void run() {
        int choice;

        do {
            displayMenu();
            cout << "Enter your choice: ";
            cin >> choice;
            cin.ignore();

            switch (choice) {
            case 1: addCustomer(); break;
            case 2: createAccount(); break;
            case 3: deposit(); break;
            case 4: withdraw(); break;
            case 5: transfer(); break;
            case 6: viewAccount(); break;
            case 7: viewCustomer(); break;
            case 8: applyInterest(); break;
            case 9: displayAllCustomers(); break;
            case 10: displayAllAccounts(); break;
            case 11: displayBankInfo(); break;
            case 0: cout << "\nThank you for using Bank Management System!\n"; break;
            default: cout << "Invalid choice! Please try again.\n";
            }

            if (choice != 0) {
                cout << "\nPress Enter to continue...";
                cin.get();
            }

        } while (choice != 0);
    }

    void displayMenu() {
        cout << "\n---------------------------------" << endl;
        cout << "  BANK MANAGEMENT SYSTEM" << endl;
        cout << "--------------------------------" << endl;
        cout << "1. Add New Customer" << endl;
        cout << "2. Create New Account" << endl;
        cout << "3. Deposit Money" << endl;
        cout << "4. Withdraw Money" << endl;
        cout << "5. Transfer Funds" << endl;
        cout << "6. View Account Details" << endl;
        cout << "7. View Customer Information" << endl;
        cout << "8. Apply Interest (Savings)" << endl;
        cout << "9. View All Customers" << endl;
        cout << "10. View All Accounts" << endl;
        cout << "11. View Bank Information" << endl;
        cout << "0. Exit" << endl;
        cout << "-------------------------------------" << endl;
    }
};

// ===================== MAIN FUNCTION =====================
int main() {
    BankManagementSystem bank;
    bank.run();
    return 0;
}