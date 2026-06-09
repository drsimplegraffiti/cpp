#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>
#include <sqlite3.h>

// sudo apt install libsqlite3-dev
// g++ sandbox.cpp -o main -lsqlite3

// ─── TRANSACTION ─────────────────────────────────────────────────────────────
struct Transaction {
    std::string type;
    double amount;
    double balance;
    std::string timestamp;

    Transaction(std::string t, double a, double b, std::string ts = "") {
        type = t;
        amount = a;
        balance = b;
        if (ts.empty()) {
            time_t now = time(0);
            timestamp = std::string(ctime(&now));
            timestamp.pop_back();
        } else {
            timestamp = ts;
        }
    }
};

// ─── DATABASE ─────────────────────────────────────────────────────────────────
class Database {
    sqlite3* db;

public:
    Database(const std::string& path) {
        if (sqlite3_open(path.c_str(), &db) != SQLITE_OK) {
            std::cerr << "Failed to open database: " << sqlite3_errmsg(db) << "\n";
            exit(1);
        }
        // Enable WAL for safer concurrent writes
        sqlite3_exec(db, "PRAGMA journal_mode=WAL;", nullptr, nullptr, nullptr);
        initSchema();
    }

    ~Database() {
        sqlite3_close(db);
    }

    void initSchema() {
        const char* sql =
            "CREATE TABLE IF NOT EXISTS accounts ("
            "  account_number TEXT PRIMARY KEY,"
            "  name           TEXT NOT NULL,"
            "  balance        REAL NOT NULL DEFAULT 0,"
            "  pin            TEXT NOT NULL"
            ");"
            "CREATE TABLE IF NOT EXISTS transactions ("
            "  id             INTEGER PRIMARY KEY AUTOINCREMENT,"
            "  account_number TEXT NOT NULL,"
            "  type           TEXT NOT NULL,"
            "  amount         REAL NOT NULL,"
            "  balance        REAL NOT NULL,"
            "  timestamp      TEXT NOT NULL,"
            "  FOREIGN KEY(account_number) REFERENCES accounts(account_number)"
            ");";

        char* err = nullptr;
        if (sqlite3_exec(db, sql, nullptr, nullptr, &err) != SQLITE_OK) {
            std::cerr << "Schema error: " << err << "\n";
            sqlite3_free(err);
            exit(1);
        }
    }

    // Returns true if account with that number already exists
    bool accountExists(const std::string& accNum) {
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db,
            "SELECT 1 FROM accounts WHERE account_number = ?;", -1, &stmt, nullptr);
        sqlite3_bind_text(stmt, 1, accNum.c_str(), -1, SQLITE_STATIC);
        bool exists = (sqlite3_step(stmt) == SQLITE_ROW);
        sqlite3_finalize(stmt);
        return exists;
    }

    bool saveAccount(const std::string& accNum, const std::string& name,
                     double balance, const std::string& pin) {
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db,
            "INSERT INTO accounts(account_number, name, balance, pin) VALUES(?,?,?,?);",
            -1, &stmt, nullptr);
        sqlite3_bind_text(stmt, 1, accNum.c_str(),  -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 2, name.c_str(),    -1, SQLITE_STATIC);
        sqlite3_bind_double(stmt, 3, balance);
        sqlite3_bind_text(stmt, 4, pin.c_str(),     -1, SQLITE_STATIC);
        bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
        sqlite3_finalize(stmt);
        return ok;
    }

    void begin()  { sqlite3_exec(db, "BEGIN;",  nullptr, nullptr, nullptr); }
    void commit() { sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr); }

    bool updateBalance(const std::string& accNum, double newBalance) {
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db,
            "UPDATE accounts SET balance = ? WHERE account_number = ?;",
            -1, &stmt, nullptr);
        sqlite3_bind_double(stmt, 1, newBalance);
        sqlite3_bind_text(stmt,  2, accNum.c_str(), -1, SQLITE_STATIC);
        bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
        sqlite3_finalize(stmt);
        return ok;
    }

    void saveTransaction(const std::string& accNum, const Transaction& t) {
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db,
            "INSERT INTO transactions(account_number, type, amount, balance, timestamp)"
            " VALUES(?,?,?,?,?);",
            -1, &stmt, nullptr);
        sqlite3_bind_text(stmt,   1, accNum.c_str(),      -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt,   2, t.type.c_str(),      -1, SQLITE_STATIC);
        sqlite3_bind_double(stmt, 3, t.amount);
        sqlite3_bind_double(stmt, 4, t.balance);
        sqlite3_bind_text(stmt,   5, t.timestamp.c_str(), -1, SQLITE_STATIC);
        sqlite3_step(stmt);
        sqlite3_finalize(stmt);
    }

    // Fetch account row — returns false if not found
    bool loadAccount(const std::string& accNum,
                     std::string& name, double& balance, std::string& pin) {
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db,
            "SELECT name, balance, pin FROM accounts WHERE account_number = ?;",
            -1, &stmt, nullptr);
        sqlite3_bind_text(stmt, 1, accNum.c_str(), -1, SQLITE_STATIC);
        if (sqlite3_step(stmt) != SQLITE_ROW) {
            sqlite3_finalize(stmt);
            return false;
        }
        name    = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        balance = sqlite3_column_double(stmt, 1);
        pin     = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        sqlite3_finalize(stmt);
        return true;
    }

    std::vector<Transaction> loadTransactions(const std::string& accNum) {
        std::vector<Transaction> txns;
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db,
            "SELECT type, amount, balance, timestamp"
            " FROM transactions WHERE account_number = ? ORDER BY id;",
            -1, &stmt, nullptr);
        sqlite3_bind_text(stmt, 1, accNum.c_str(), -1, SQLITE_STATIC);
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            std::string type = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            double amount    = sqlite3_column_double(stmt, 1);
            double balance   = sqlite3_column_double(stmt, 2);
            std::string ts   = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            txns.emplace_back(type, amount, balance, ts);
        }
        sqlite3_finalize(stmt);
        return txns;
    }
};

// ─── ACCOUNT ─────────────────────────────────────────────────────────────────
struct Account {
    std::string name;
    std::string accountNumber;
    double balance;
    std::string pin;
    std::vector<Transaction> transactions;
    Database* db; // non-owning pointer

    Account(std::string n, std::string accNum, double bal,
            std::string p, Database* database)
        : name(n), accountNumber(accNum), balance(bal), pin(p), db(database)
    {
        // Load transaction history from DB
        transactions = db->loadTransactions(accountNumber);
    }

    bool verifyPin(const std::string& inputPin) {
        return pin == inputPin;
    }

    void deposit(double amount) {
        if (amount <= 0) { std::cout << "Invalid deposit amount\n"; return; }
        balance += amount;
        Transaction t("DEPOSIT", amount, balance);
        transactions.push_back(t);
        db->updateBalance(accountNumber, balance);
        db->saveTransaction(accountNumber, t);
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Deposit successful. New balance: $" << balance << "\n";
    }

    void withdraw(double amount) {
        if (amount <= 0) { std::cout << "Invalid withdrawal amount\n"; return; }
        if (amount > balance) { std::cout << "Insufficient funds\n"; return; }
        balance -= amount;
        Transaction t("WITHDRAWAL", amount, balance);
        transactions.push_back(t);
        db->updateBalance(accountNumber, balance);
        db->saveTransaction(accountNumber, t);
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Withdrawal successful. New balance: $" << balance << "\n";
    }

    bool transfer(Account& recipient, double amount) {
        if (amount <= 0) { std::cout << "Invalid transfer amount\n"; return false; }
        if (amount > balance) { std::cout << "Insufficient funds\n"; return false; }

        balance -= amount;
        recipient.balance += amount;

        Transaction tOut("TRANSFER OUT to " + recipient.name, amount, balance);
        Transaction tIn("TRANSFER IN from " + name, amount, recipient.balance);

        transactions.push_back(tOut);
        recipient.transactions.push_back(tIn);

        // Persist both sides atomically
        db->begin();
        db->updateBalance(accountNumber, balance);
        db->updateBalance(recipient.accountNumber, recipient.balance);
        db->saveTransaction(accountNumber, tOut);
        db->saveTransaction(recipient.accountNumber, tIn);
        db->commit();

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Transfer successful. New balance: $" << balance << "\n";
        return true;
    }

    void printStatement() {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "\n─── Statement for " << name << " (" << accountNumber << ") ───\n";
        if (transactions.empty()) { std::cout << "No transactions yet\n"; return; }
        std::cout << std::left
                  << std::setw(30) << "TYPE"
                  << std::setw(12) << "AMOUNT"
                  << std::setw(12) << "BALANCE"
                  << "DATE\n";
        std::cout << std::string(80, '-') << "\n";
        for (auto& t : transactions) {
            std::cout << std::left
                      << std::setw(30) << t.type
                      << "$" << std::setw(11) << t.amount
                      << "$" << std::setw(11) << t.balance
                      << t.timestamp << "\n";
        }
        std::cout << "\nCurrent Balance: $" << balance << "\n";
    }
};

// ─── BANK ─────────────────────────────────────────────────────────────────────
struct Bank {
    std::string bankName;
    Database db;

    Bank(const std::string& name, const std::string& dbPath)
        : bankName(name), db(dbPath) {}

    bool createAccount(const std::string& name, const std::string& accNum,
                       double initialBalance, const std::string& pin) {
        if (db.accountExists(accNum)) {
            std::cout << "Account number already exists\n";
            return false;
        }
        if (!db.saveAccount(accNum, name, initialBalance, pin)) {
            std::cout << "Failed to create account\n";
            return false;
        }
        // Record the initial deposit as a transaction
        Transaction t("INITIAL DEPOSIT", initialBalance, initialBalance);
        db.saveTransaction(accNum, t);

        std::cout << "\nAccount created successfully!\n";
        std::cout << "Account Number: " << accNum << "\n";
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Initial Balance: $" << initialBalance << "\n";
        return true;
    }

    // Returns heap-allocated Account or nullptr — caller must delete
    Account* findAccount(const std::string& accNum) {
        std::string name, pin;
        double balance;
        if (!db.loadAccount(accNum, name, balance, pin)) return nullptr;
        return new Account(name, accNum, balance, pin, &db);
    }

    Account* login(const std::string& accNum, const std::string& pin) {
        Account* acc = findAccount(accNum);
        if (!acc) { std::cout << "Account not found\n"; return nullptr; }
        if (!acc->verifyPin(pin)) {
            std::cout << "Invalid PIN\n";
            delete acc;
            return nullptr;
        }
        std::cout << "\nWelcome back, " << acc->name << "!\n";
        return acc;
    }
};

// ─── MENUS ───────────────────────────────────────────────────────────────────
void accountMenu(Account* acc, Bank& bank) {
    int choice;
    do {
        std::cout << "\n─── " << bank.bankName << " ───\n";
        std::cout << "Account: " << acc->name << " | Balance: $"
                  << std::fixed << std::setprecision(2) << acc->balance << "\n";
        std::cout << "1. Deposit\n2. Withdraw\n3. Transfer\n4. View Statement\n5. Logout\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                double amount;
                std::cout << "Enter deposit amount: $";
                std::cin >> amount;
                acc->deposit(amount);
                break;
            }
            case 2: {
                double amount;
                std::cout << "Enter withdrawal amount: $";
                std::cin >> amount;
                acc->withdraw(amount);
                break;
            }
            case 3: {
                std::string recipientAccNum;
                double amount;
                std::cout << "Enter recipient account number: ";
                std::cin >> recipientAccNum;
                if (recipientAccNum == acc->accountNumber) {
                    std::cout << "Cannot transfer to same account\n";
                    break;
                }
                Account* recipient = bank.findAccount(recipientAccNum);
                if (!recipient) { std::cout << "Recipient account not found\n"; break; }
                std::cout << "Enter transfer amount: $";
                std::cin >> amount;
                acc->transfer(*recipient, amount);
                delete recipient;
                break;
            }
            case 4:
                acc->printStatement();
                break;
            case 5:
                std::cout << "Logged out\n";
                break;
            default:
                std::cout << "Invalid choice\n";
        }
    } while (choice != 5);
}

void mainMenu(Bank& bank) {
    int choice;
    do {
        std::cout << "\n═══ " << bank.bankName << " ═══\n";
        std::cout << "1. Login\n2. Create Account\n3. Exit\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::string accNum, pin;
                std::cout << "Account Number: "; std::cin >> accNum;
                std::cout << "PIN: ";            std::cin >> pin;
                Account* acc = bank.login(accNum, pin);
                if (acc) { accountMenu(acc, bank); delete acc; }
                break;
            }
            case 2: {
                std::string name, accNum, pin;
                double initialBalance;
                std::cout << "Full Name: ";
                std::cin.ignore();
                std::getline(std::cin, name);
                std::cout << "Account Number: ";  std::cin >> accNum;
                std::cout << "Initial Deposit: $"; std::cin >> initialBalance;
                std::cout << "Set PIN: ";          std::cin >> pin;
                bank.createAccount(name, accNum, initialBalance, pin);
                break;
            }
            case 3:
                std::cout << "Thank you for banking with " << bank.bankName << "\n";
                break;
            default:
                std::cout << "Invalid choice\n";
        }
    } while (choice != 3);
}

// ─── MAIN ─────────────────────────────────────────────────────────────────────
int main() {
    Bank bank("XyBank", "bank.db");

    // Seed accounts only if they don't exist yet
    bank.createAccount("Jude Smith",  "ACC001", 5000.00, "1234");
    bank.createAccount("Josh Coffey", "ACC002", 3000.00, "5678");

    mainMenu(bank);
    return 0;
}
