/* entry.c - add, view, search and delete expenses */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "expense.h"

/* Prints the table heading line. */
static void printHeader(void)
{
    printf("\n%-4s %-10s %-28s %-14s %10s  %-7s\n",
           "ID", "Date", "Description", "Category", "Amount", "Payment");
    printf("---------------------------------------------------------------------------------\n");
}

/* Prints one expense as a table row. */
static void printRow(const struct Expense *e)
{
    printf("%-4d %02d-%02d-%04d %-28.28s %-14.14s %10.2f  %-7s\n",
           e->id, e->date.day, e->date.month, e->date.year,
           e->description, e->category, e->amount, e->payment);
}

/* Copies src into dst in lower case (own helper, no strcasestr). */
static void toLowerStr(const char *src, char *dst, int size)
{
    int i;
    for (i = 0; src[i] != '\0' && i < size - 1; i++)
        dst[i] = (char)tolower((unsigned char)src[i]);
    dst[i] = '\0';
}

/* Returns the array position of the expense with this id, or -1. */
static int findById(int id)
{
    int i;
    for (i = 0; i < expenseCount; i++)
        if (expenses[i].id == id) return i;
    return -1;
}

/* Asks the user for one new expense and stores it. */
void addExpense(void)
{
    struct Expense e;
    char buf[LINE_SIZE];
    struct Date d, today;
    int n;

    if (expenseCount >= MAX_EXPENSES) {
        printf("Storage full. Delete some expenses first.\n");
        return;
    }
    today = getToday();
    e.amount = readFloat("Enter amount (Rs.): ", 0.01f);
    snprintf(e.category, sizeof e.category, "%s", categoryNames[chooseCategory()]);

    for (;;) {                                   /* description */
        readLine("Enter description (max 79 chars): ", buf, sizeof buf);
        if (buf[0] == '\0') { printf("Description cannot be empty.\n"); continue; }
        if (strlen(buf) > 79) { printf("Too long. Maximum is 79 characters.\n"); continue; }
        if (strchr(buf, '|') != NULL) { printf("The '|' character is not allowed.\n"); continue; }
        break;
    }
    strcpy(e.description, buf);          /* length already checked <= 79 */

    for (;;) {                                   /* date */
        readLine("Enter date as dd mm yyyy (press Enter for today): ", buf, sizeof buf);
        if (buf[0] == '\0') { d = today; break; }
        n = 0;
        if (sscanf(buf, "%d %d %d %n", &d.day, &d.month, &d.year, &n) == 3
            && buf[n] == '\0' && isValidDate(d)) break;
        printf("Invalid date. Example: 29 02 2028\n");
    }
    e.date = d;
    snprintf(e.payment, sizeof e.payment, "%s", paymentNames[choosePayment()]);

    e.id = nextId++;
    expenses[expenseCount++] = e;
    printf("Expense added successfully. ID = %d\n", e.id);
}

/* Shows every expense in a table with the grand total. */
void viewExpenses(void)
{
    int i;
    float total = 0.0f;
    if (expenseCount == 0) { printf("No expenses recorded yet.\n"); return; }
    printHeader();
    for (i = 0; i < expenseCount; i++) {
        printRow(&expenses[i]);
        total += expenses[i].amount;
    }
    printf("---------------------------------------------------------------------------------\n");
    printf("Total of %d expenses: Rs. %.2f\n", expenseCount, total);
}

/* Searches by category, description keyword (case-insensitive) or ID. */
void searchExpense(void)
{
    int choice, i, found = 0, cat, id;
    float total = 0.0f;
    char key[LINE_SIZE], lowKey[LINE_SIZE], lowDesc[LINE_SIZE];

    if (expenseCount == 0) { printf("No expenses recorded yet.\n"); return; }
    printf("\nSearch by:\n 1) Category\n 2) Description keyword\n 3) ID\n");
    choice = readInt("Choose 1-3: ", 1, 3);

    if (choice == 1) cat = chooseCategory(); else cat = 0;
    if (choice == 2) {
        for (;;) {
            if (readLine("Enter keyword: ", key, sizeof key) > 0) break;
            printf("Keyword cannot be empty.\n");
        }
        toLowerStr(key, lowKey, sizeof lowKey);
    }
    if (choice == 3) id = readInt("Enter expense ID: ", 1, 1000000); else id = 0;

    for (i = 0; i < expenseCount; i++) {
        int match = 0;
        if (choice == 1) match = (strcmp(expenses[i].category, categoryNames[cat]) == 0);
        else if (choice == 2) {
            toLowerStr(expenses[i].description, lowDesc, sizeof lowDesc);
            match = (strstr(lowDesc, lowKey) != NULL);
        } else match = (expenses[i].id == id);

        if (match) {
            if (!found) printHeader();
            printRow(&expenses[i]);
            total += expenses[i].amount;
            found++;
        }
    }
    if (!found) printf("No matching expenses found.\n");
    else printf("Matches: %d   Total: Rs. %.2f\n", found, total);
}

/* Deletes one expense by ID after confirmation. IDs are never reused. */
void deleteExpense(void)
{
    int id, pos, i;
    if (expenseCount == 0) { printf("No expenses to delete.\n"); return; }
    id = readInt("Enter ID of expense to delete: ", 1, 1000000);
    pos = findById(id);
    if (pos < 0) { printf("No expense with ID %d.\n", id); return; }
    printHeader();
    printRow(&expenses[pos]);
    if (readInt("Delete this record? 1) Yes  2) No: ", 1, 2) != 1) {
        printf("Delete cancelled.\n");
        return;
    }
    for (i = pos; i < expenseCount - 1; i++)    /* shift left over the deleted slot */
        expenses[i] = expenses[i + 1];
    expenseCount--;
    printf("Expense %d deleted.\n", id);
}
