# Daily Expenses Tracker For Hostel Students

A simple, menu-driven console application written in pure C to help hostel students track daily expenses, manage their monthly budget, and monitor mess and room rent due dates.

## Features
- **Expense Entry:** Record daily spending with amount, category, date, description, and payment method (UPI, Cash, Card).
- **View & Search:** View all saved expenses in a table and search by category, description, or ID.
- **Budget Manager:** Set a monthly budget, track remaining balance, and calculate how many days the budget will last.
- **Spending Summary:** View category-wise totals, percentages, and highest/lowest spending categories.
- **Dues & Rent Alerts:** Track mess and room rent due dates with alerts and daily savings targets.
- **File Storage:** Automatically saves and loads all data using `expenses.txt`.

## Project Structure
- `main.c` – Main menu, navigation loop, and date helpers
- `entry.c` – Expense entry, viewing, searching, and deleting records
- `budget.c` – Monthly budget tracking and days-left calculation
- `summary.c` – Category-wise spending summary report
- `dues.c` – Mess and room rent due alerts
- `storage.c` – File handling (`expenses.txt`)
- `expense.h` – Shared structures, constants, and function declarations

## How to Run
Compile all source files using GCC:
```bash
gcc main.c entry.c budget.c summary.c dues.c storage.c -o expense_tracker
```

Run the application:
```bash
./expense_tracker
```


## Team Members
- **Vipul Vijay Patil** (306)
- **Nilkanth Pundlik Patil** (311)
- **Vighnesh Vijay Pawar** (317)
- **Rohit Diwanaji Suryavanshi** (322)

**Guided By:** Prof. I. I. Tamboli  
*Department of Computer Science & Engineering, TKIET, Warananagar (A.Y. 2026-27)*