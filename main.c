/* main.c - global data, helper functions, menu loop */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "expense.h"

/* ---- global data (declared extern in expense.h) ---- */
struct Expense expenses[MAX_EXPENSES];
int expenseCount = 0;
int nextId = 1;
struct Due dues[MAX_DUES];
int dueCount = 0;
float monthlyBudget = 0.0f;

const char *categoryNames[NUM_CATEGORIES] = {
    "Mess Extras", "Snacks", "Travel", "Recharge", "Stationery",
    "Laundry", "Medical", "Personal Care", "Other"
};
const char *paymentNames[NUM_PAYMENTS] = { "UPI", "Cash", "Card", "Other" };

/* Returns today's date from the system clock. */
struct Date getToday(void)
{
    struct Date d = {1, 1, 2026};          /* fallback if the clock fails */
    time_t t = time(NULL);
    struct tm *lt = localtime(&t);
    if (lt != NULL) {
        d.day = lt->tm_mday;
        d.month = lt->tm_mon + 1;          /* tm_mon is 0-11 */
        d.year = lt->tm_year + 1900;       /* tm_year counts from 1900 */
    }
    return d;
}

/* Returns 1 if year y is a leap year, else 0. */
int isLeapYear(int y)
{
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

/* Returns the number of days in month m of year y (0 if m is invalid). */
int daysInMonth(int m, int y)
{
    static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m < 1 || m > 12) return 0;
    if (m == 2 && isLeapYear(y)) return 29;
    return days[m - 1];
}

/* Returns 1 if d is a real calendar date (year 2000-2100), else 0. */
int isValidDate(struct Date d)
{
    if (d.year < 2000 || d.year > 2100) return 0;
    if (d.month < 1 || d.month > 12) return 0;
    return d.day >= 1 && d.day <= daysInMonth(d.month, d.year);
}

/* Prints the prompt, reads one line with fgets and removes the newline.
   Returns the length of the text. If input has ended (EOF) it saves and exits
   so that the program can never loop forever. */
int readLine(const char *prompt, char *buf, int size)
{
    char *nl;
    int c;
    printf("%s", prompt);
    fflush(stdout);
    if (fgets(buf, size, stdin) == NULL) {
        printf("\nInput ended. Saving and exiting.\n");
        saveExpenses();
        exit(0);
    }
    nl = strchr(buf, '\n');
    if (nl != NULL) {
        *nl = '\0';
    } else {                               /* line was too long: throw away the rest */
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    return (int)strlen(buf);
}

/* Asks until the user types a whole number between min and max. */
int readInt(const char *prompt, int min, int max)
{
    char buf[LINE_SIZE];
    char *end;
    long v;
    for (;;) {
        readLine(prompt, buf, sizeof buf);
        if (buf[0] == '\0') { printf("Input cannot be empty. Try again.\n"); continue; }
        v = strtol(buf, &end, 10);
        if (end == buf) { printf("Please enter a number, not text.\n"); continue; }
        while (*end == ' ' || *end == '\t') end++;
        if (*end != '\0') { printf("Invalid number. Try again.\n"); continue; }
        if (v < min || v > max) {
            printf("Please enter a number between %d and %d.\n", min, max);
            continue;
        }
        return (int)v;
    }
}

/* Asks until the user types a decimal number >= min (and below 1 billion). */
float readFloat(const char *prompt, float min)
{
    char buf[LINE_SIZE];
    char *end;
    double v;
    for (;;) {
        readLine(prompt, buf, sizeof buf);
        if (buf[0] == '\0') { printf("Input cannot be empty. Try again.\n"); continue; }
        v = strtod(buf, &end);
        if (end == buf) { printf("Please enter a number, not text.\n"); continue; }
        while (*end == ' ' || *end == '\t') end++;
        if (*end != '\0') { printf("Invalid number. Try again.\n"); continue; }
        if (v != v || v < min || v > 1000000000.0) {   /* v != v catches NaN */
            printf("Amount must be at least %.2f and below 1000000000.\n", (double)min);
            continue;
        }
        return (float)v;
    }
}

/* Adds up all expenses that fall in the given month and year. */
float monthTotal(int month, int year)
{
    float total = 0.0f;
    int i;
    for (i = 0; i < expenseCount; i++)
        if (expenses[i].date.month == month && expenses[i].date.year == year)
            total += expenses[i].amount;
    return total;
}

/* Prints the category list and returns the chosen index (0-8). */
int chooseCategory(void)
{
    int i;
    printf("Categories:\n");
    for (i = 0; i < NUM_CATEGORIES; i++)
        printf("  %d. %s\n", i + 1, categoryNames[i]);
    return readInt("Choose category number: ", 1, NUM_CATEGORIES) - 1;
}

/* Prints the payment list and returns the chosen index (0-3). */
int choosePayment(void)
{
    int i;
    printf("Payment methods:\n");
    for (i = 0; i < NUM_PAYMENTS; i++)
        printf("  %d. %s\n", i + 1, paymentNames[i]);
    return readInt("Choose payment number: ", 1, NUM_PAYMENTS) - 1;
}

/* Finds a category name in the list; unknown names count as "Other". */
int categoryIndex(const char *name)
{
    int i;
    for (i = 0; i < NUM_CATEGORIES; i++)
        if (strcmp(name, categoryNames[i]) == 0) return i;
    return NUM_CATEGORIES - 1;
}

/* Prints the main menu. */
static void showMenu(void)
{
    printf("\n========================================\n");
    printf("   DAILY EXPENSES TRACKER - HOSTEL\n");
    printf("========================================\n");
    printf("1. Add Expense\n2. View All Expenses\n3. Search Expense\n");
    printf("4. Set Monthly Budget\n5. Budget Status\n6. Spending Summary\n");
    printf("7. Budget Days Left\n8. Dues & Rent Alerts\n9. Delete Expense\n");
    printf("0. Save & Exit\n");
}

/* Program start: load data, then repeat the menu until the user exits. */
int main(void)
{
    int choice;
    loadExpenses();
    do {
        showMenu();
        choice = readInt("Enter your choice: ", 0, 99);
        switch (choice) {
            case 1: addExpense();      break;
            case 2: viewExpenses();    break;
            case 3: searchExpense();   break;
            case 4: setBudget();       break;
            case 5: budgetStatus();    break;
            case 6: spendingSummary(); break;
            case 7: budgetDaysLeft();  break;
            case 8: duesMenu();        break;
            case 9: deleteExpense();   break;
            case 0: saveExpenses();
                    printf("Goodbye!\n"); break;
            default: printf("Invalid choice. Please pick 0-9.\n");
        }
    } while (choice != 0);
    return 0;
}
