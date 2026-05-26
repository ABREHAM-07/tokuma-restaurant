#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <windows.h>
#include <conio.h>

using namespace std;

// ============================================================
//  TOKUMA RESTORANT Management System
//  Colorful interactive console UI
// ============================================================

HANDLE hConsole;

// ---------- Colors ----------
void setColor(int fg, int bg = 0) {
    SetConsoleTextAttribute(hConsole, (WORD)(bg * 16 + fg));
}
void resetColor() { setColor(15, 0); }

void cls() { system("cls"); }

// ---------- Data ----------
struct MenuItem  { int id; string name; double price; };
struct OrderItem { string name; double unitPrice; int qty; double subtotal; };

const vector<MenuItem> FOOD_MENU = {
    { 1,  "Burger",            150.0 },
    { 2,  "Pizza",             300.0 },
    { 3,  "Pasta",             180.0 },
    { 4,  "Fried Rice",        200.0 },
    { 5,  "Chicken Curry",     250.0 },
    { 6,  "Beef Steak",        350.0 },
    { 7,  "Salad",             120.0 },
    { 8,  "Sandwich",          130.0 },
    { 9,  "Soup",              100.0 },
    { 10, "Fish Fry",          270.0 },
    { 11, "Tibs",              280.0 },
    { 12, "Kitfo",             320.0 },
    { 13, "Shiro",             110.0 },
    { 14, "Firfir",            140.0 },
    { 15, "Rice with Chicken", 240.0 },
    { 16, "Rice with Beef",    260.0 },
    { 17, "Egg Sandwich",      100.0 },
    { 18, "French Fries",       90.0 },
    { 19, "Doro Wat",          350.0 },
    { 20, "Injera with Meat",  300.0 }
};

const vector<MenuItem> DRINK_MENU = {
    { 1,  "Water",        20.0 },
    { 2,  "Coffee",       30.0 },
    { 3,  "Tea",          25.0 },
    { 4,  "Coca-Cola",    40.0 },
    { 5,  "Pepsi",        40.0 },
    { 6,  "Juice",        50.0 },
    { 7,  "Milkshake",    70.0 },
    { 8,  "Sprite",       40.0 },
    { 9,  "Fanta",        40.0 },
    { 10, "Energy Drink", 80.0 }
};

const double TAX = 0.02;  // 2% service charge

// ---------- Helpers ----------
void printLine(char c = '=', int w = 54) {
    setColor(14); // yellow
    cout << string(w, c) << "\n";
    resetColor();
}

void printCentered(const string& s, int w = 54, int fg = 14) {
    int p = (w - (int)s.size()) / 2;
    if (p < 0) p = 0;
    setColor(fg);
    cout << string(p, ' ') << s << "\n";
    resetColor();
}

void banner() {
    printLine('=');
    printCentered("  TOKUMA  RESTORANT  ", 54, 14);   // yellow
    printCentered("Management System",     54, 11);   // light cyan
    printLine('=');
}

int readInt(int lo, int hi) {
    int v;
    while (true) {
        setColor(15);
        if (cin >> v && v >= lo && v <= hi) { resetColor(); return v; }
        cin.clear(); cin.ignore(1000, '\n');
        setColor(12);
        cout << "  Please enter a number between " << lo << " and " << hi << ": ";
        resetColor();
    }
}

// ---------- Draw menu with checkmarks ----------
void drawMenu(const vector<MenuItem>& menu,
              const string& title,
              const vector<int>& qtys,   // qty per item (0 = not selected)
              int hdrColor, int rowColor) {

    cout << "\n";
    setColor(hdrColor);
    cout << "  " << string(52, '-') << "\n";
    printCentered(title, 54, hdrColor);
    cout << "  " << string(52, '-') << "\n";
    resetColor();

    // column header
    setColor(11); // light cyan
    cout << "  " << left << setw(4) << "No"
         << setw(24) << "Item"
         << right << setw(11) << "Price(ETB)"
         << "   Status\n";
    setColor(14);
    cout << "  " << string(52, '-') << "\n";
    resetColor();

    for (int i = 0; i < (int)menu.size(); i++) {
        bool selected = qtys[i] > 0;

        // row number
        setColor(11);
        cout << "  " << left << setw(4) << menu[i].id;

        // item name
        if (selected) setColor(10); else setColor(rowColor);
        cout << setw(24) << menu[i].name;

        // price
        setColor(13); // magenta
        cout << right << setw(11) << fixed << setprecision(2) << menu[i].price;

        // checkmark / quantity
        if (selected) {
            setColor(10); // green
            cout << "   [OK] x" << qtys[i];
        } else {
            setColor(8); // gray
            cout << "   [ ]";
        }
        cout << "\n";
        resetColor();
    }

    setColor(14);
    cout << "  " << string(52, '-') << "\n";
    resetColor();
}

// ---------- Running order summary ----------
void showSummary(const vector<MenuItem>& menu,
                 const vector<int>& qtys,
                 const string& type) {
    double total = 0;
    int    count = 0;
    for (int i = 0; i < (int)menu.size(); i++) {
        if (qtys[i] > 0) { total += menu[i].price * qtys[i]; count++; }
    }
    if (count == 0) return;

    setColor(10);
    cout << "\n  Your " << type << " so far:\n";
    for (int i = 0; i < (int)menu.size(); i++) {
        if (qtys[i] > 0) {
            cout << "    [OK] " << left << setw(22) << menu[i].name
                 << " x" << qtys[i]
                 << "  = " << fixed << setprecision(2)
                 << menu[i].price * qtys[i] << " ETB\n";
        }
    }
    setColor(14);
    cout << "  " << string(40, '-') << "\n";
    setColor(11);
    cout << "  " << type << " Total: " << fixed << setprecision(2) << total << " ETB\n";    resetColor();
}

// ---------- Interactive order for one category ----------
vector<OrderItem> takeOrder(const vector<MenuItem>& menu,
                            const string& title,
                            const string& type,
                            int hdrColor, int rowColor) {
    vector<int> qtys(menu.size(), 0);

    while (true) {
        cls();
        banner();
        drawMenu(menu, title, qtys, hdrColor, rowColor);
        showSummary(menu, qtys, type);

        cout << "\n";
        setColor(14);
        cout << "  Enter item number to select/change  |  0 = Done\n";
        resetColor();
        setColor(15);
        cout << "  Your choice: ";
        resetColor();

        int choice = readInt(0, (int)menu.size());
        if (choice == 0) break;

        int idx = choice - 1;

        // Show selected item info
        cls();
        banner();
        drawMenu(menu, title, qtys, hdrColor, rowColor);

        cout << "\n";
        setColor(11);
        cout << "  Selected: ";
        setColor(10);
        cout << menu[idx].name;
        setColor(11);
        cout << "  (" << fixed << setprecision(2) << menu[idx].price << " ETB each)\n";
        resetColor();

        setColor(14);
        cout << "  Enter quantity (0 to cancel): ";
        resetColor();
        int qty = readInt(0, 99);

        if (qty == 0) {
            qtys[idx] = 0; // deselect
        } else {
            qtys[idx] = qty;
            setColor(10);
            cout << "  [OK] Added: " << menu[idx].name
                 << " x" << qty
                 << " = " << fixed << setprecision(2)
                 << menu[idx].price * qty << " ETB\n";
            resetColor();
            Sleep(700); // brief pause so user sees confirmation
        }
    }

    // Build result
    vector<OrderItem> result;
    for (int i = 0; i < (int)menu.size(); i++) {
        if (qtys[i] > 0) {
            OrderItem o;
            o.name      = menu[i].name;
            o.unitPrice = menu[i].price;
            o.qty       = qtys[i];
            o.subtotal  = menu[i].price * qtys[i];
            result.push_back(o);
        }
    }
    return result;
}

// ---------- Receipt ----------
void generateReceipt(int chair,
                     const vector<OrderItem>& food,
                     const vector<OrderItem>& drink) {
    double foodTotal  = 0;
    double drinkTotal = 0;
    for (auto& i : food)  foodTotal  += i.subtotal;
    for (auto& i : drink) drinkTotal += i.subtotal;
    double sub   = foodTotal + drinkTotal;
    double tax   = sub * TAX;
    double total = sub + tax;

    cls();
    cout << "\n";
    printLine('=');
    printCentered("TOKUMA  RESTORANT", 54, 14);
    printLine('=');

    setColor(11);
    cout << "  Chair Number : " << chair << "\n";
    resetColor();
    printLine('-');

    if (!food.empty()) {
        setColor(10);
        cout << "  FOOD ORDERS:\n";
        for (auto& i : food) {
            setColor(15);
            cout << "    " << left << setw(24) << i.name
                 << " x" << left << setw(3) << i.qty
                 << "  " << fixed << setprecision(2) << i.unitPrice
                 << " x " << i.qty
                 << right << setw(6) << " = "
                 << setw(8) << i.subtotal << " ETB\n";
        }
        setColor(10);
        cout << right << setw(46) << "Food Total : "
             << setw(8) << fixed << setprecision(2) << foodTotal << " ETB\n";
        resetColor();
    }

    if (!drink.empty()) {
        setColor(9);
        cout << "  DRINK ORDERS:\n";
        for (auto& i : drink) {
            setColor(15);
            cout << "    " << left << setw(24) << i.name
                 << " x" << left << setw(3) << i.qty
                 << "  " << fixed << setprecision(2) << i.unitPrice
                 << " x " << i.qty
                 << right << setw(6) << " = "
                 << setw(8) << i.subtotal << " ETB\n";
        }
        setColor(9);
        cout << right << setw(46) << "Drink Total : "
             << setw(8) << fixed << setprecision(2) << drinkTotal << " ETB\n";
        resetColor();
    }

    printLine('-');
    setColor(15);
    cout << right << setw(46) << "Subtotal : "
         << setw(8) << fixed << setprecision(2) << sub   << " ETB\n";
    setColor(12);
    cout << right << setw(46) << "Tax (2%) : "
         << setw(8) << fixed << setprecision(2) << tax   << " ETB\n";
    printLine('-');
    setColor(14);
    cout << right << setw(46) << "TOTAL PAYMENT : "
         << setw(8) << fixed << setprecision(2) << total << " ETB\n";
    resetColor();
    printLine('=');
    printCentered("THANK YOU FOR VISITING TOKUMA RESTORANT", 54, 10);
    printLine('=');
    cout << "\n";
}

// ---------- New Order ----------
void newOrder() {
    cls();
    banner();
    cout << "\n";
    setColor(11);
    cout << "  Enter Chair / Table Number: ";
    resetColor();
    int chair = readInt(1, 9999);

    // Food
    vector<OrderItem> foodOrders = takeOrder(
        FOOD_MENU, "FOOD MENU  (type number to select)", "Food",
        14,  15);

    // Drinks
    vector<OrderItem> drinkOrders = takeOrder(
        DRINK_MENU, "DRINKS MENU  (type number to select)", "Drinks",
        9, 15);

    if (foodOrders.empty() && drinkOrders.empty()) {
        cls(); banner();
        setColor(12);
        cout << "\n  No items selected. Returning to main menu.\n\n";
        resetColor();
        cout << "  Press any key..."; _getch();
        return;
    }

    generateReceipt(chair, foodOrders, drinkOrders);

    setColor(11);
    cout << "  Press any key to return to main menu...";
    resetColor();
    _getch();
}

// ---------- View-only menu ----------
void viewMenu(const vector<MenuItem>& menu, const string& title,
              int hdrColor, int rowColor) {
    cls();
    banner();
    vector<int> empty(menu.size(), 0);
    drawMenu(menu, title, empty, hdrColor, rowColor);
    cout << "\n";
    setColor(14);
    cout << "  Press any key to go back...";
    resetColor();
    _getch();
}

// ---------- Main Menu ----------
void showMainMenu() {
    cls();
    banner();
    cout << "\n";
    setColor(10);  cout << "   [1]  New Customer Order\n";
    setColor(11);  cout << "   [2]  View Food Menu\n";
    setColor(9);   cout << "   [3]  View Drinks Menu\n";
    setColor(12);  cout << "   [0]  Exit\n\n";
    resetColor();
    printLine('-');
    setColor(15);
    cout << "   Enter your choice: ";
    resetColor();
}

// ---------- Main ----------
int main() {
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTitleA("TOKUMA RESTORANT Management System");

    int choice;
    do {
        showMainMenu();
        choice = readInt(0, 3);
        switch (choice) {
            case 1: newOrder(); break;
            case 2: viewMenu(FOOD_MENU,  "FOOD MENU",   14, 15); break;
            case 3: viewMenu(DRINK_MENU, "DRINKS MENU",  9, 15); break;
            case 0:
                cls(); banner();
                cout << "\n";
                printCentered("Goodbye! See you again.", 54, 10);
                cout << "\n\n";
                break;
        }
    } while (choice != 0);

    resetColor();
    return 0;
}
