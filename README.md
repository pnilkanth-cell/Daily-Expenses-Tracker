# Daily Expenses Tracker for Hostel Students

A simple C-based expense tracking application designed to help hostel students manage their daily expenses, monitor budgets, keep track of dues, and review their spending.

## About the Project

Managing daily expenses while living in a hostel can be difficult. This project provides a simple, menu-driven solution that helps students organize and track their expenses using a C program.

The project uses separate C source files to organize different functionalities and file handling for data storage.

## Features

- **Expense Management:** Add and manage daily expense entries.
- **Budget Management:** Manage and monitor budget-related information.
- **Dues Management:** Keep track of pending dues.
- **Expense Summary:** Review expense information through summaries.
- **File Handling:** Store project data using text files.
- **Modular Structure:** Separate source files for different functionalities.

## Technologies Used

- Programming Language: C
- Concepts: Functions, Structures (if used), Modular Programming, File Handling
- Compiler: GCC
- Data Storage: Text File

## Project Structure

```text
Daily-Expenses-Tracker/
│
├── main.c
├── budget.c
├── dues.c
├── entry.c
├── storage.c
├── summary.c
├── expense.h
├── expenses.txt
├── README.md
└── .gitignore
```

## How to Run

### 1. Clone the repository

```bash
git clone https://github.com/YOUR-USERNAME/Daily-Expenses-Tracker.git
```

### 2. Navigate to the project directory

```bash
cd Daily-Expenses-Tracker
```

### 3. Compile the program

```bash
gcc main.c budget.c dues.c entry.c storage.c summary.c -o expense_tracker
```

### 4. Run the program

On Windows:

```bash
.\expense_tracker.exe
```

On Linux:

```bash
./expense_tracker
```

**Note:** Make sure GCC is installed and configured on your system.

## Data Storage

The application uses a text file (`expenses.txt`) for storing expense-related information.

## Future Improvements

- Add expense categories.
- Generate monthly expense reports.
- Improve the user interface.
- Add more budget analysis features.

## Author

**Nilkanth Patil**

- GitHub: [pnilkanth-cell](https://github.com/pnilkanth-cell)
- LinkedIn: [Connect on LinkedIn](https://www.linkedin.com/in/nilkanth-patil-91104b386/)

---

*Developed as a student project to practice C programming and file handling.*