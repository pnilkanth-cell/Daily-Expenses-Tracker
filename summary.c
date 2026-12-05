/* summary.c - category-wise spending summary for the current month */
#include <stdio.h>
#include <string.h>
#include "expense.h"

/* Prints totals, per-category share, highest/lowest and a star bar chart. */
void spendingSummary(void)
{
    struct Date today = getToday();
    float catTotal[NUM_CATEGORIES] = {0};
    float total = 0.0f, maxTotal = 0.0f, minTotal = 0.0f;
    int count = 0, i, high = -1, low = -1, stars, s;

    for (i = 0; i < expenseCount; i++) {
        if (expenses[i].date.month == today.month && expenses[i].date.year == today.year) {
            catTotal[categoryIndex(expenses[i].category)] += expenses[i].amount;
            total += expenses[i].amount;
            count++;
        }
    }
    if (count == 0) { printf("No expenses recorded for this month.\n"); return; }

    printf("\n--- Spending Summary (%02d-%04d) ---\n", today.month, today.year);
    printf("Total spent  : Rs. %.2f\n", total);
    printf("Transactions : %d\n", count);
    printf("Average      : Rs. %.2f\n\n", total / (float)count);

    for (i = 0; i < NUM_CATEGORIES; i++) {
        if (catTotal[i] <= 0.0f) continue;
        if (high < 0 || catTotal[i] > maxTotal) { high = i; maxTotal = catTotal[i]; }
        if (low < 0 || catTotal[i] < minTotal)  { low = i;  minTotal = catTotal[i]; }
    }
    for (i = 0; i < NUM_CATEGORIES; i++) {
        if (catTotal[i] <= 0.0f) continue;
        printf("%-14s Rs. %9.2f  %5.1f%%  ", categoryNames[i], catTotal[i],
               catTotal[i] / total * 100.0f);
        stars = (int)(catTotal[i] / maxTotal * 40.0f);   /* longest bar = 40 stars */
        if (stars < 1) stars = 1;
        for (s = 0; s < stars; s++) putchar('*');
        putchar('\n');
    }
    printf("\nHighest category: %s (Rs. %.2f)\n", categoryNames[high], maxTotal);
    printf("Lowest category : %s (Rs. %.2f)\n", categoryNames[low], minTotal);

    if (monthlyBudget > 0.0f) {
        printf("\nBudget    : Rs. %.2f\n", monthlyBudget);
        printf("Remaining : Rs. %.2f\n", monthlyBudget - total);
        printf("Used      : %.1f%%\n", total / monthlyBudget * 100.0f);
    }
}
