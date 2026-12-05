/* budget.c - monthly budget, budget status and days-left prediction */
#include <stdio.h>
#include "expense.h"

/* Asks for the monthly budget and stores it. */
void setBudget(void)
{
    monthlyBudget = readFloat("Enter monthly budget (Rs.): ", 1.0f);
    printf("Monthly budget set to Rs. %.2f\n", monthlyBudget);
}

/* Shows budget, spent, remaining and % used for the current month. */
void budgetStatus(void)
{
    struct Date today = getToday();
    float spent, remaining, percent;

    if (monthlyBudget <= 0.0f) {
        printf("Budget is not set. Please use option 4 first.\n");
        return;
    }
    spent = monthTotal(today.month, today.year);
    remaining = monthlyBudget - spent;
    percent = spent / monthlyBudget * 100.0f;

    printf("\n--- Budget Status (%02d-%04d) ---\n", today.month, today.year);
    printf("Budget    : Rs. %.2f\n", monthlyBudget);
    printf("Spent     : Rs. %.2f\n", spent);
    printf("Remaining : Rs. %.2f\n", remaining);
    printf("Used      : %.1f%%\n", percent);

    if (spent > monthlyBudget)
        printf("ALERT: You have exceeded your budget by Rs. %.2f!\n", spent - monthlyBudget);
    else if (percent >= 90.0f)
        printf("WARNING: You have used %.1f%% of your budget!\n", percent);
}

/* Predicts on which day of the month the budget will run out. */
void budgetDaysLeft(void)
{
    struct Date today = getToday();
    float spent, remaining, dailyAverage, safeDailyLimit, ratio;
    int dim, daysLeft, runOutDay;

    if (monthlyBudget <= 0.0f) { printf("Set a budget first (option 4).\n"); return; }
    spent = monthTotal(today.month, today.year);
    if (spent <= 0.0f) { printf("No spending yet this month, so no prediction.\n"); return; }
    remaining = monthlyBudget - spent;
    if (remaining <= 0.0f) { printf("Budget already finished.\n"); return; }

    dim = daysInMonth(today.month, today.year);
    dailyAverage = spent / (float)today.day;      /* today.day >= 1, never zero */
    ratio = remaining / dailyAverage;
    if (ratio > 1000.0f) ratio = 1000.0f;         /* avoid int overflow */
    daysLeft = (int)ratio;
    runOutDay = today.day + daysLeft;

    printf("\n--- Budget Days Left ---\n");
    printf("Budget         : Rs. %.2f\n", monthlyBudget);
    printf("Spent so far   : Rs. %.2f\n", spent);
    printf("Remaining      : Rs. %.2f\n", remaining);
    printf("Days passed    : %d of %d\n", today.day, dim);
    printf("Daily average  : Rs. %.2f  (%.2f / %d)\n", dailyAverage, spent, today.day);
    printf("Days budget lasts from today: %d  (%.2f / %.2f)\n", daysLeft, remaining, dailyAverage);

    if (runOutDay < dim) {
        safeDailyLimit = remaining / (float)(dim - today.day + 1);
        printf("Budget will run out on %02d-%02d-%04d.\n", runOutDay, today.month, today.year);
        printf("WARNING: It ends %d days before month end!\n", dim - runOutDay);
        printf("Safe daily limit: Rs. %.2f  (%.2f / %d days)\n",
               safeDailyLimit, remaining, dim - today.day + 1);
    } else {
        printf("Your budget will last till month end. Good job!\n");
    }
}
