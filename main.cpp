#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>
#include <algorithm>
using namespace std;

struct Ticket {
    string from;
    string to;
    double fare;
    string date;
    string time;
};

struct User {
    string username;
    string password;
    double balance;
    bool hasPass;
    string passType;
    string passExpiry;
    vector<Ticket> history;
};

string getCurrentDateTime() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buffer[80];
    strftime(buffer, 80, "%Y-%m-%d %H:%M:%S", ltm);
    return string(buffer);
}

string getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buffer[80];
    strftime(buffer, 80, "%Y-%m-%d", ltm);
    return string(buffer);
}

bool userExists(const string& username) {
    ifstream file("users.txt");
    string line;
    while (getline(file, line)) {
        if (line == username) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

void saveUser(const User& user) {
    ofstream file("data/" + user.username + ".txt");
    file << user.password << endl;
    file << user.balance << endl;
    file << user.hasPass << endl;
    file << user.passType << endl;
    file << user.passExpiry << endl;
    file << user.history.size() << endl;
    for (const auto& ticket : user.history) {
        file << ticket.from << "|" << ticket.to << "|" << ticket.fare << "|" << ticket.date << "|" << ticket.time << endl;
    }
    file.close();
}

User loadUser(const string& username) {
    User user;
    user.username = username;
    ifstream file("data/" + username + ".txt");
    getline(file, user.password);
    file >> user.balance;
    file >> user.hasPass;
    file.ignore();
    getline(file, user.passType);
    getline(file, user.passExpiry);
    int historySize;
    file >> historySize;
    file.ignore();
    for (int i = 0; i < historySize; i++) {
        Ticket ticket;
        string line;
        getline(file, line);
        size_t pos = 0;
        pos = line.find('|');
        ticket.from = line.substr(0, pos);
        line = line.substr(pos + 1);
        pos = line.find('|');
        ticket.to = line.substr(0, pos);
        line = line.substr(pos + 1);
        pos = line.find('|');
        ticket.fare = stod(line.substr(0, pos));
        line = line.substr(pos + 1);
        pos = line.find('|');
        ticket.date = line.substr(0, pos);
        ticket.time = line.substr(pos + 1);
        user.history.push_back(ticket);
    }
    file.close();
    return user;
}

void registerUser() {
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    if (userExists(username)) {
        cout << "Username already exists.\n";
        return;
    }
    cout << "Enter password: ";
    cin >> password;
    
    User user;
    user.username = username;
    user.password = password;
    user.balance = 0.0;
    user.hasPass = false;
    user.passType = "none";
    user.passExpiry = "none";
    
    ofstream userFile("users.txt", ios::app);
    userFile << username << endl;
    userFile.close();
    
    saveUser(user);
    cout << "Registration successful!\n";
}

User* loginUser() {
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    if (!userExists(username)) {
        cout << "User not found.\n";
        return nullptr;
    }
    cout << "Enter password: ";
    cin >> password;
    
    User* user = new User(loadUser(username));
    if (user->password != password) {
        cout << "Incorrect password.\n";
        delete user;
        return nullptr;
    }
    cout << "Login successful!\n";
    return user;
}

double calculateFare(const string& from, const string& to) {
    vector<string> routes = {"Vijaynagar", "Ranip", "Sabarmati", "Shahpur", "Old Wadaj", "Vadaj", "Usmanpura", "Mithakhali", "Navrangpura", "CEPT", "IIM", "Vastrapur", "Bodakdev", "Thaltej", "Prahlad Nagar", "Satellite"};
    
    auto resolveStop = [&](const string& s) -> int {
        // try numeric input first
        try {
            int n = stoi(s);
            if (n >= 1 && n <= (int)routes.size()) return n - 1;
        } catch (...) {}
        // case-insensitive name match
        string sl = s;
        transform(sl.begin(), sl.end(), sl.begin(), ::tolower);
        for (int i = 0; i < (int)routes.size(); i++) {
            string rl = routes[i];
            transform(rl.begin(), rl.end(), rl.begin(), ::tolower);
            if (rl == sl) return i;
        }
        return -1;
    };

    int fromIdx = resolveStop(from), toIdx = resolveStop(to);
    
    if (fromIdx == -1 || toIdx == -1) return -1;
    
    int distance = abs(fromIdx - toIdx);
    if (distance <= 3) return 5.0;
    else if (distance <= 6) return 10.0;
    else if (distance <= 10) return 15.0;
    else return 20.0;
}

void displayRoutes() {
    cout << "\n=== BRTS Routes ===\n";
    vector<string> routes = {"Vijaynagar", "Ranip", "Sabarmati", "Shahpur", "Old Wadaj", "Vadaj", "Usmanpura", "Mithakhali", "Navrangpura", "CEPT", "IIM", "Vastrapur", "Bodakdev", "Thaltej", "Prahlad Nagar", "Satellite"};
    for (int i = 0; i < routes.size(); i++) {
        cout << i + 1 << ". " << routes[i] << endl;
    }
    cout << "\nFare Structure:\n";
    cout << "0-3 stops: Rs. 5\n";
    cout << "4-6 stops: Rs. 10\n";
    cout << "7-10 stops: Rs. 15\n";
    cout << "11+ stops: Rs. 20\n";
}

void bookTicket(User& user) {
    vector<string> routes = {"Vijaynagar", "Ranip", "Sabarmati", "Shahpur", "Old Wadaj", "Vadaj", "Usmanpura", "Mithakhali", "Navrangpura", "CEPT", "IIM", "Vastrapur", "Bodakdev", "Thaltej", "Prahlad Nagar", "Satellite"};
    auto resolveStop = [&](const string& s) -> int {
        try { int n = stoi(s); if (n >= 1 && n <= (int)routes.size()) return n - 1; } catch (...) {}
        string sl = s; transform(sl.begin(), sl.end(), sl.begin(), ::tolower);
        for (int i = 0; i < (int)routes.size(); i++) {
            string rl = routes[i]; transform(rl.begin(), rl.end(), rl.begin(), ::tolower);
            if (rl == sl) return i;
        }
        return -1;
    };

    displayRoutes();
    string from, to;
    cout << "\nEnter boarding stop (name or number): ";
    cin.ignore();
    getline(cin, from);
    cout << "Enter destination stop (name or number): ";
    getline(cin, to);

    int fromIdx = resolveStop(from), toIdx = resolveStop(to);
    if (fromIdx == -1 || toIdx == -1) { cout << "Invalid stop. Please use the name or number from the list.\n"; return; }
    if (fromIdx == toIdx) { cout << "Boarding and destination cannot be the same.\n"; return; }

    string fromName = routes[fromIdx], toName = routes[toIdx];
    double fare = calculateFare(fromName, toName);

    if (user.hasPass) {
        cout << "Using pass. No fare deducted.\n";
        fare = 0.0;
    } else {
        if (user.balance < fare) { cout << "Insufficient balance. Please recharge.\n"; return; }
        user.balance -= fare;
    }

    Ticket ticket;
    ticket.from = fromName;
    ticket.to = toName;
    ticket.fare = fare;
    string datetime = getCurrentDateTime();
    ticket.date = datetime.substr(0, 10);
    ticket.time = datetime.substr(11);
    user.history.push_back(ticket);

    saveUser(user);
    cout << "\nTicket booked successfully!\n";
    cout << "From: " << fromName << " To: " << toName << endl;
    cout << "Fare: Rs. " << fare << endl;
    cout << "Remaining balance: Rs. " << user.balance << endl;
}

void rechargeBalance(User& user) {
    double amount;
    cout << "Enter amount to recharge: Rs. ";
    cin >> amount;
    if (amount <= 0) {
        cout << "Invalid amount.\n";
        return;
    }
    user.balance += amount;
    saveUser(user);
    cout << "Recharge successful! New balance: Rs. " << user.balance << endl;
}

void buyPass(User& user) {
    if (user.hasPass) {
        cout << "You already have an active pass.\n";
        cout << "Pass Type: " << user.passType << endl;
        cout << "Expires on: " << user.passExpiry << endl;
        return;
    }
    
    cout << "\n=== Available Passes ===\n";
    cout << "1. Daily Pass - Rs. 50\n";
    cout << "2. Weekly Pass - Rs. 300\n";
    cout << "3. Monthly Pass - Rs. 1000\n";
    cout << "Enter choice: ";
    int choice;
    cin >> choice;
    
    double cost;
    string passType;
    int days;
    
    switch (choice) {
        case 1:
            cost = 50;
            passType = "Daily";
            days = 1;
            break;
        case 2:
            cost = 300;
            passType = "Weekly";
            days = 7;
            break;
        case 3:
            cost = 1000;
            passType = "Monthly";
            days = 30;
            break;
        default:
            cout << "Invalid choice.\n";
            return;
    }
    
    if (user.balance < cost) {
        cout << "Insufficient balance. Please recharge.\n";
        return;
    }
    
    user.balance -= cost;
    user.hasPass = true;
    user.passType = passType;
    
    time_t now = time(0);
    now += days * 24 * 60 * 60;
    tm* ltm = localtime(&now);
    char buffer[80];
    strftime(buffer, 80, "%Y-%m-%d", ltm);
    user.passExpiry = string(buffer);
    
    saveUser(user);
    cout << passType << " pass purchased successfully!\n";
    cout << "Valid until: " << user.passExpiry << endl;
    cout << "Remaining balance: Rs. " << user.balance << endl;
}

void viewHistory(const User& user) {
    if (user.history.empty()) {
        cout << "No travel history.\n";
        return;
    }
    
    cout << "\n=== Travel History ===\n";
    cout << left << setw(15) << "From" << setw(15) << "To" << setw(10) << "Fare" << setw(15) << "Date" << "Time" << endl;
    cout << string(70, '-') << endl;
    for (const auto& ticket : user.history) {
        cout << left << setw(15) << ticket.from << setw(15) << ticket.to << setw(10) << ticket.fare << setw(15) << ticket.date << ticket.time << endl;
    }
}

void userMenu(User& user) {
    while (true) {
        cout << "\n=== User Menu ===\n";
        cout << "Balance: Rs. " << user.balance;
        if (user.hasPass) {
            cout << " | Pass: " << user.passType << " (Expires: " << user.passExpiry << ")";
        }
        cout << endl;
        cout << "1. Book Ticket\n";
        cout << "2. Recharge Balance\n";
        cout << "3. Buy Pass\n";
        cout << "4. View Travel History\n";
        cout << "5. View Routes\n";
        cout << "6. Logout\n";
        cout << "Enter choice: ";
        int choice;
        cin >> choice;
        
        switch (choice) {
            case 1:
                bookTicket(user);
                break;
            case 2:
                rechargeBalance(user);
                break;
            case 3:
                buyPass(user);
                break;
            case 4:
                viewHistory(user);
                break;
            case 5:
                displayRoutes();
                break;
            case 6:
                return;
            default:
                cout << "Invalid choice.\n";
        }
    }
}

void adminPanel() {
    string password;
    cout << "Enter admin password: ";
    cin >> password;
    if (password != "admin123") {
        cout << "Incorrect password.\n";
        return;
    }
    
    while (true) {
        cout << "\n=== Admin Panel ===\n";
        cout << "1. View All Users\n";
        cout << "2. View User Details\n";
        cout << "3. Back\n";
        cout << "Enter choice: ";
        int choice;
        cin >> choice;
        
        if (choice == 1) {
            ifstream file("users.txt");
            string username;
            cout << "\n=== All Users ===\n";
            while (getline(file, username)) {
                cout << username << endl;
            }
            file.close();
        } else if (choice == 2) {
            string username;
            cout << "Enter username: ";
            cin >> username;
            if (!userExists(username)) {
                cout << "User not found.\n";
                continue;
            }
            User user = loadUser(username);
            cout << "\n=== User Details ===\n";
            cout << "Username: " << user.username << endl;
            cout << "Balance: Rs. " << user.balance << endl;
            cout << "Has Pass: " << (user.hasPass ? "Yes" : "No") << endl;
            if (user.hasPass) {
                cout << "Pass Type: " << user.passType << endl;
                cout << "Pass Expiry: " << user.passExpiry << endl;
            }
            cout << "Total Trips: " << user.history.size() << endl;
            viewHistory(user);
        } else if (choice == 3) {
            return;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

int main() {
    system("mkdir -p data");
    
    cout << "=== BRTS Smart Ticketing System ===\n";
    
    while (true) {
        cout << "\n1. Register\n";
        cout << "2. Login\n";
        cout << "3. Admin Panel\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        int choice;
        cin >> choice;
        
        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2: {
                User* user = loginUser();
                if (user != nullptr) {
                    userMenu(*user);
                    delete user;
                }
                break;
            }
            case 3:
                adminPanel();
                break;
            case 4:
                cout << "Exiting.\n";
                return 0;
            default:
                cout << "Invalid choice.\n";
        }
    }
    
    return 0;
}
