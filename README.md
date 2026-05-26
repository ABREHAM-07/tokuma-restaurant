# TOKUMA RESTORANT Management System

A C++ console-based restaurant management system with a colorful interactive UI.

## Features
- Interactive colored menu with numbered selection
- 20 food items and 10 drink items
- Chair/table number management
- Automatic bill calculation with 2% service charge
- Detailed receipt generation showing per-item breakdown

## How to Compile
```bash
g++ -std=c++17 -o tokuma_restaurant.exe tokuma_restaurant.cpp
```

## How to Run
```bash
.\tokuma_restaurant.exe
```

## Usage
1. Select **New Customer Order** from the main menu
2. Enter your chair/table number
3. Type the item number from the food menu to select it, enter quantity
4. Type `0` when done with food, then repeat for drinks
5. Receipt is generated automatically with subtotal, 2% tax, and total

## Tech
- Language: C++
- Platform: Windows (uses Windows Console API for colors)
