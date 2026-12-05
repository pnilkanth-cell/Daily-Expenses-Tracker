/* dues.c - mess / room rent dues and alerts */
#include <stdio.h>
#include <string.h>
#include "expense.h"

/* Returns how many days from today until the due day (this or next month). */
static int daysUntilDue(int dueDay, struct Date today)
{
    int dim = daysInMonth(today.month, today.year);
    int nextDim, effective;
    if (dueDay > dim) effective = dim;            /* clamp for short months */
    else effective = dueDay;
    if (effective >= today.day) return effective - today.day;
    if (today.month == 12) nextDim = daysInMonth(1, today.year + 1);
    else nextDim = daysInMonth(today.month + 1, today.year);
    if (dueDay > nextDim) dueDay = nextDim;
    return (dim - today.day) + dueDay;
}

/* Adds a new due (name, amount, day of month). */
static void addDue(void)
{
    char buf[LINE_SIZE];
    if (dueCount >= MAX_DUES) { printf("Dues list is full (max %d).\n", MAX_DUES); return; }
    for (;;) {
        readLine("Enter due name (e.g. Mess Rent): ", buf, sizeof buf);
        if (buf[0] == '\0') { printf("Name cannot be empty.\n"); continue; }
        if (strlen(buf) > 29) { printf("Too long. Maximum is 29 characters.\n"); continue; }
        if (strchr(buf, '|') != NULL) { printf("The '|' character is not allowed.\n"); continue; }
        break;
    }
    strcpy(dues[dueCount].name, buf);  /* length already checked <= 29 */
    dues[dueCount].amount = readFloat("Enter amount (Rs.): ", 0.01f);
    dues[dueCount].dueDay = readInt("Enter due day of month (1-31): ", 1, 31);
    dueCount++;
    printf("Due added.\n");
}

/* Shows all dues with days left, alerts and an affordability check. */
static void viewDues(void)
{
    struct Date today = getToday();
    float total = 0.0f, available, shortfall;
    int i, left, minLeft = 1000;

    if (dueCount == 0) { printf("No dues added yet.\n"); return; }
    printf("\n%-3s %-20s %10s %8s %10s\n", "No", "Name", "Amount", "Due Day", "Days Left");
    for (i = 0; i < dueCount; i++) {
        left = daysUntilDue(dues[i].dueDay, today);
        total += dues[i].amount;
        if (left < minLeft) minLeft = left;
        printf("%-3d %-20.20s %10.2f %8d %10d", i + 1, dues[i].name,
               dues[i].amount, dues[i].dueDay, left);
        if (left == 0) printf("   DUE TODAY!");
        else if (left <= 3) printf("   WARNING: due very soon!");
        putchar('\n');
    }
    available = monthlyBudget - monthTotal(today.month, today.year);
    printf("\nTotal dues      : Rs. %.2f\n", total);
    printf("Budget available: Rs. %.2f\n", available);
    if (available < total) {
        shortfall = total - available;
        if (minLeft < 1) minLeft = 1;
        printf("Shortfall: Rs. %.2f. Save Rs. %.2f per day (for %d days).\n",
               shortfall, shortfall / (float)minLeft, minLeft);
    } else {
        printf("You can cover all dues.\n");
    }
}

/* Deletes one due chosen by its list number. */
static void deleteDue(void)
{
    int i, n;
    if (dueCount == 0) { printf("No dues to delete.\n"); return; }
    for (i = 0; i < dueCount; i++)
        printf("%d. %s  Rs. %.2f  day %d\n", i + 1, dues[i].name, dues[i].amount, dues[i].dueDay);
    n = readInt("Enter number to delete: ", 1, dueCount);
    for (i = n - 1; i < dueCount - 1; i++) dues[i] = dues[i + 1];
    dueCount--;
    printf("Due deleted.\n");
}

/* Dues submenu. */
void duesMenu(void)
{
    int choice;
    do {
        printf("\n--- Dues & Rent Alerts ---\n1) Add due\n2) View dues with alerts\n3) Delete due\n4) Back\n");
        choice = readInt("Choose 1-4: ", 1, 4);
        if (choice == 1) addDue();
        else if (choice == 2) viewDues();
        else if (choice == 3) deleteDue();
    } while (choice != 4);
}
