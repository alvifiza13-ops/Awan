#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
using namespace std;
void viewMarket();
void header();
void portfolio();
void buyStock();
void sellStock();
void nextDay();
bool login();
bool registerUser();
void wallet();
string symbols[6] = {"DOT", "ETH", "AVAX", "BTC", "TSLA", "KSM"};
double prices[6]  = {150.50, 250.75, 120.30, 110.25, 180.60, 350.40};
double oldPrices[6] = {0};
int shares[6] = {0};
double cash = 10000;
int days = 0;
int q;
int main() {
    header();
    cout << "\n|%%%%%%%%%%%% LOGIN SYSTEM %%%%%%%%%%%%|\n";
    int choice;
    cout << "1. Login\n2. Register\nChoose: ";
    cin >> choice;
    if (choice == 1) {
        if (!login()) {
            cout << "Login failed. Exiting...";
            return 0;
        }
    }
    else if (choice == 2) {
        if (!registerUser()) return 0;
        cout << "Registration successful! Please login now.\n";
        if (!login()) return 0;
    }
    else {
        cout << "Invalid option!";
        return 0;
    }

    cout << "\n|%%%%%%%%%% TRADING SIMULATOR %%%%%%%%%%|\n";
    cout << "Starting Cash: $" << cash << "\n";
    while (true) {
        system("color 0E");
        cout<<"\n|%%%%%%%%%%%%%%|Here's the Option List|%%%%%%%%%%%%%%|\n";
        cout << "\n 1. View Market";
        cout << "\n 2. View Portfolio";
        cout << "\n 3. Buy Stock";
        cout << "\n 4. Sell Stock";
        cout << "\n 5. Next Day";
        cout << "\n 6. Wallet";
        cout << "\n 0. Exit";
        cout << "\n Choose option: ";
        int op;
        cin >> op;
        if (op == 1) viewMarket();
        else if (op == 2) portfolio();
        else if (op == 3) buyStock();
        else if (op == 4) sellStock();
        else if (op == 5) nextDay();
        else if (op == 6) wallet();
        else if (op == 0) {
            cout << "Final Cash: $" << cash << "\nThanks for playing!\n";
            break;
        }
        else cout << "Invalid option.\n";
    }
    return 0;
}
void header() {
   system("color 06"); 
   cout << "============================================================\n";
   cout << "                C R Y P T O    A U R A                      \n";
   cout << "============================================================\n";
   cout << "     ____   ____    _   _    ____     _____   ___            \n";
   cout << "    / ___| |  _ \\    | | |  |   _ \\  |_   _|/ _ \\          \n";
   cout << "   | |     | |_) | | |_| |  | |_) |   | |  | | | |          \n";
   cout << "   | |___  |  _ <  |_ _  |  |  __/    | |  | |_| |          \n";
   cout << "   \\____|  |_| \\\\  ___|  |_ |         |_|   \\___/           \n";
   cout << "============================================================\n";
   cout << "          A SIMPLE CRYPTO TRADING SIMULATOR                 \n";
   cout << "============================================================\n";
}
bool login() {
cout << "\n|%%%%%%%%%%%% LOGIN %%%%%%%%%%%%|\n";
   system("color 01"); 
    string user, pass, u, p;
    cout << "\nEnter Username: ";
    cin >> user;
    cout << "Enter Password: ";
    cin >> pass;

    ifstream file("users.txt");
    while (file >> u >> p) {
        if (u == user && p == pass) {
            cout << "Login Successful!\n";
            return true;
        }
    }
    return false;

}

bool registerUser() {
cout << "\n|%%%%%%%%%%%% REGISTER %%%%%%%%%%%%|\n";
   system("color 03"); 
    string user, pass;
    cout << "\nChoose a Username: ";
    cin >> user;
    cout << "Choose a Password: ";
    cin >> pass;

    ofstream file("users.txt", ios::app);
    file << user << " " << pass << "\n";
    return true;
}

void portfolio() {
   system("color 05"); 
    cout << "\n|%%%%%%%%%% PORTFOLIO %%%%%%%%%%%|\n";
    cout << "Cash: $" << cash << "\n";

    double total = cash;
    for (int i = 0; i < 6; i++) {
        if (shares[i] > 0) {
            double value = shares[i] * prices[i];
            total += value;
            cout << symbols[i] << " Shares: " << shares[i]
                 << " Value: $" << value << "\n";
        }
    }
    cout << "Total Portfolio Value: $" << total << "\n";
 system("cls");
}
void viewMarket() { 
   system("color 07"); 
cout << "\n|%%%%%%%%%%%%% MARKET DATA %%%%%%%%%%%%%|\n"; 
cout << "SYMBOL PRICE CHANGE%\n"; 
for (int i = 0; i < 6; i++) {
 double change = (oldPrices[i] == 0) ? 0 :
 ((prices[i] - oldPrices[i]) / oldPrices[i]) * 100; 
cout << symbols[i] << " $" << prices[i] << " " << change << "%\n";
 }
 }
void buyStock() {
    cout << "\n|%%%%%%%%%%%% BUY STOCK %%%%%%%%%%%%|\n";
    system("color 02"); 
    string sym;
    cout << "Enter symbol: ";
    cin >> sym;

    int index = -1;
    for (int i = 0; i < 6; i++)
        if (symbols[i] == sym) index = i;

    if (index == -1) {
        cout << "Invalid symbol!\n";
        return;
    }

    cout << "Enter quantity: ";
    cin >> q;

    double cost = q * prices[index];
    if (cost <= cash) {
        shares[index] += q;
        cash -= cost;
        cout << "Bought " << q << " shares of " << symbols[index] 
             << " for $" << cost << "\n";
    } else {
        cout << "Not enough cash to buy " << q << " shares of " << symbols[index] << "\n";
    }
 system("cls");
}

void sellStock() {
    cout << "\n|%%%%%%%%%%%% SELL STOCK %%%%%%%%%%%%|\n";
    system("color 04"); 
    string sym;
    cout << "Enter symbol: ";
    cin >> sym;

    int index = -1;
    for (int i = 0; i < 6; i++)
        if (symbols[i] == sym) index = i;

    if (index == -1) {
        cout << "Invalid symbol!\n";
        return;
    }

    cout << "Enter quantity: ";
    cin >> q;

    if (q <= shares[index]) {
        shares[index] -= q;
        double received = q * prices[index];
        cash += received;
        cout << "Sold " << q << " shares of " << symbols[index] 
             << " for $" << received << "\n";
    } else {
        cout << "You don't have " << q << " shares of " << symbols[index] << " to sell\n";
    }
 system("cls");
}
void nextDay() {
    cout << "\n|%%%%%%%%%%%% FLUCTAUTION %%%%%%%%%%%%|\n";
   system("color 0A"); 
    for (int i = 0; i < 6; i++) {
        oldPrices[i] = prices[i];
        prices[i] += 5;            
    }
    days++;
 system("cls");
}

void wallet() {
   system("color 0B"); 
    int choice;
    double amount;

    cout << "\n|%%%%%%%%%%%% WALLET %%%%%%%%%%%%|\n";
    cout << "Current Balance: $" << cash << "\n";
    cout << "1. Deposit Money\n";
    cout << "2. Withdraw Money\n";
    cout << "0. Back\n";
    cout << "Choose option: ";
    cin >> choice;

    if (choice == 1) {
        cout << "Enter amount to deposit: ";
        cin >> amount;
        if (amount > 0) {
            cash += amount;
            cout << "Deposit successful!\n";
        } else {
            cout << "Invalid amount!\n";
        }
    }
    else if (choice == 2) {
        cout << "Enter amount to withdraw: ";
        cin >> amount;
        if (amount > 0 && amount <= cash) {
            cash -= amount;
            cout << "Withdrawal successful!\n";
        } else {
            cout << "Insufficient balance or invalid amount!\n";
        }
    }
 system("cls");
}

