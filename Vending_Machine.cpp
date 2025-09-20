#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <limits>

using namespace std;

// components that the vending machine uses
struct Item {
    string code;     // item code e.g. "1A"
    string name;     // item name e.g. "Mars Bar"
    double price;    // e.g. 1.25
    int category;    // 1..4
};

// global data
map<int,string>   categories;
vector<Item>      items;
map<string,Item*> lookupTable;

// set up the lookup table, items, and categories
void initializeData() {
    categories = {
        {1, "Chocolate"},
        {2, "Hot Drinks"},
        {3, "Snacks"},
        {4, "Drinks"}
    };
    items = {
        // Category 1: Chocolate
        {"1A","Mars Bar",        1.25,1},
        {"1B","Snickers",        1.30,1},
        {"1C","Twix",            1.20,1},

        // Category 2: Hot Drinks
        {"2A","Espresso",        1.50,2},
        {"2B","Cappuccino",      2.00,2},
        {"2C","Green Tea",       1.40,2},

        // Category 3: Snacks
        {"3A","Trail Mix",       1.80,3},
        {"3B","Granola Bar",     1.50,3},
        {"3C","Peanuts Pack",    1.10,3},

        // Category 4: Drinks
        {"4A","Orange Juice",    1.60,4},
        {"4B","Sparkling Water", 1.20,4},
        {"4C","Iced Tea",        1.50,4}
    };
    for (auto &it : items) {
        lookupTable[it.code] = &it;
    }
}

// The menu is shown, arranged by category
void displayMenu() {
    cout << "\n===== VENDING MACHINE MENU =====\n";
    for (auto &cat : categories) {
        cout << "\n[" << cat.first << "] " << cat.second << "\n";
        for (auto &it : items)
            if (it.category == cat.first)
                cout << "  " << it.code
                     << " - " << setw(20) << left << it.name
                     << " GBP " << fixed << setprecision(2) << it.price
                     << "\n";
    }
    cout << "=================================\n";
}

// the user is asked to input a validation code
Item* selectProduct() {
    string code;
    while (true) {
        cout << "Enter item code (e.g. 1A): ";
        cin >> code;
        if (lookupTable.count(code))
            return lookupTable[code];
        cout << "Invalid code. Please try again.\n";
    }
}

// accept cash until the required amount is paid; give back any extra change
double acceptPayment(double amountNeeded) {
    double collected = 0.0;
    while (collected + 1e-9 < amountNeeded) {
        cout << "Insert money (GBP "
             << fixed << setprecision(2)
             << (amountNeeded - collected)
             << " remaining): ";
        double coin;
        if (!(cin >> coin) || coin <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid amount. Enter digits only.\n";
            continue;
        }
        collected += coin;
    }
    return collected - amountNeeded;
}

// dispense function (1): gives the user the thing to pick up
void dispenseItem(const Item* chosen) {
    cout << "\n--- DISPENSING ITEM ---\n"
         << "Collect your " << chosen->name
         << " (" << chosen->code << ")\n"
         << "-----------------------\n\n";
}

// dispense function (2) - giving out the change
void dispenseChange(double change) {
    if (change > 1e-9) {
        cout << "--- DISPENSING CHANGE ---\n"
             << "Collect your change: GBP "
             << fixed << setprecision(2) << change
             << "\n------------------------\n\n";
    } else {
        cout << "No change due.\n\n";
    }
}

// inquire whether the user would like to make another purchase
bool morePurchases() {
    char resp;
    while (true) {
        cout << "Buy another item? (y/n): ";
        cin >> resp;
        resp = tolower(resp);
        if (resp == 'y') return true;
        if (resp == 'n') return false;
        cout << "Please enter 'y' or 'n'.\n";
    }
}

int main() {
    initializeData();
    cout << "\nWelcome to the Vending Machine!\n";

    double credit = 0.0;
    do {
        displayMenu();

        // Step 1) user selects the product
        Item* chosen = selectProduct();

        // Step 2) user pays
        if (credit + 1e-9 >= chosen->price) {
            credit -= chosen->price;
            cout << "Utilized your credit.The remaining credit: GBP "
                 << fixed << setprecision(2) << credit << "\n";
        }
        else {
            double needed = chosen->price - credit;
            cout << "You have GBP " << fixed << setprecision(2)
                 << credit << " credit, need GBP "
                 << needed << " more.\n";
            double extra = acceptPayment(needed);
            credit = extra;
        }

        // Step 3) dispense item
        dispenseItem(chosen);

        // show updated credit
        cout << "Current credit: GBP "
             << fixed << setprecision(2) << credit
             << "\n\n";
    }
    while (morePurchases());

    // Step 4) dispense whatever credit remains
    dispenseChange(credit);
    cout << "Thank you for your purchase! Goodbye.\n";
    return 0;
}