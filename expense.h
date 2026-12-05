/* expense.h - shared structs, constants, globals and function declarations */
#ifndef EXPENSE_H
#define EXPENSE_H

#define MAX_EXPENSES   1000
#define MAX_DUES       10
#define NUM_CATEGORIES 9
#define NUM_PAYMENTS   4
#define LINE_SIZE      200      /* size of the buffer used for every fgets */
#define DATA_FILE      "expenses.txt"

struct Date { int day, month, year; };

struct Expense {
    int id;
    float amount;
    char category[30];
    char description[80];
    struct Date date;
    char payment[15];
};

struct Due {
    char name[30];
    float amount;
    int dueDay;                 /* day of month, 1-31 */
};

/* Global data (defined in main.c) */
extern struct Expense expenses[MAX_EXPENSES];
extern int expenseCount;
extern int nextId;
extern struct Due dues[MAX_DUES];
extern int dueCount;
extern float monthlyBudget;
extern const char *categoryNames[NUM_CATEGORIES];
extern const char *paymentNames[NUM_PAYMENTS];

/* main.c : helpers */
struct Date getToday(void);
int   isLeapYear(int y);
int   daysInMonth(int m, int y);
int   isValidDate(struct Date d);
int   readLine(const char *prompt, char *buf, int size);
int   readInt(const char *prompt, int min, int max);
float readFloat(const char *prompt, float min);
float monthTotal(int month, int year);
int   chooseCategory(void);
int   choosePayment(void);
int   categoryIndex(const char *name);

/* entry.c */
void addExpense(void);
void viewExpenses(void);
void searchExpense(void);
void deleteExpense(void);

/* budget.c */
void setBudget(void);
void budgetStatus(void);
void budgetDaysLeft(void);

/* summary.c */
void spendingSummary(void);

/* dues.c */
void duesMenu(void);

/* storage.c */
void saveExpenses(void);
void loadExpenses(void);

#endif
