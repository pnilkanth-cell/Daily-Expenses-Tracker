/* storage.c - save and load expenses.txt */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "expense.h"

/* Writes the budget, dues and expenses to expenses.txt. */
void saveExpenses(void)
{
    FILE *fp = fopen(DATA_FILE, "w");
    int i;
    if (fp == NULL) { printf("Error: could not open %s for writing.\n", DATA_FILE); return; }
    fprintf(fp, "BUDGET|%.2f\n", monthlyBudget);
    for (i = 0; i < dueCount; i++)
        fprintf(fp, "DUE|%s|%.2f|%d\n", dues[i].name, dues[i].amount, dues[i].dueDay);
    for (i = 0; i < expenseCount; i++)
        fprintf(fp, "EXPENSE|%d|%.2f|%s|%s|%d|%d|%d|%s\n", expenses[i].id, expenses[i].amount,
                expenses[i].category, expenses[i].description, expenses[i].date.day,
                expenses[i].date.month, expenses[i].date.year, expenses[i].payment);
    fclose(fp);
    printf("Saved %d records.\n", 1 + dueCount + expenseCount);
}

/* Splits line at '|' into fields[]; returns the field count (-1 if too many). */
static int splitFields(char *line, char *fields[], int maxFields)
{
    int n = 0;
    char *p = line;
    fields[n++] = p;
    for (; *p != '\0'; p++) {
        if (*p == '|') {
            if (n >= maxFields) return -1;
            *p = '\0';
            fields[n++] = p + 1;
        }
    }
    return n;
}

/* Converts text to int; returns 1 on success, 0 if it is not a clean number. */
static int toInt(const char *s, int *out)
{
    char *end;
    long v;
    if (*s == '\0') return 0;
    v = strtol(s, &end, 10);
    if (*end != '\0' || v < -1000000L || v > 1000000L) return 0;
    *out = (int)v;
    return 1;
}

/* Converts text to float; returns 1 on success, 0 otherwise. */
static int toFloat(const char *s, float *out)
{
    char *end;
    double v;
    if (*s == '\0') return 0;
    v = strtod(s, &end);
    if (*end != '\0' || v != v || v < 0.0 || v > 1000000000.0) return 0;
    *out = (float)v;
    return 1;
}

/* Reads expenses.txt (if it exists) and skips bad lines safely. */
void loadExpenses(void)
{
    FILE *fp = fopen(DATA_FILE, "r");
    char line[LINE_SIZE * 2];
    char *f[12];
    int n, loaded = 0, skipped = 0, ok, maxId = 0;

    if (fp == NULL) return;                       /* first run: no file yet */
    while (fgets(line, sizeof line, fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;
        n = splitFields(line, f, 12);
        ok = 0;
        if (n == 2 && strcmp(f[0], "BUDGET") == 0) {
            ok = toFloat(f[1], &monthlyBudget);
        } else if (n == 4 && strcmp(f[0], "DUE") == 0 && dueCount < MAX_DUES) {
            struct Due d;
            if (f[1][0] != '\0' && strlen(f[1]) < sizeof d.name && toFloat(f[2], &d.amount)
                && d.amount > 0.0f && toInt(f[3], &d.dueDay) && d.dueDay >= 1 && d.dueDay <= 31) {
                strcpy(d.name, f[1]);
                dues[dueCount++] = d;
                ok = 1;
            }
        } else if (n == 9 && strcmp(f[0], "EXPENSE") == 0 && expenseCount < MAX_EXPENSES) {
            struct Expense e;
            if (toInt(f[1], &e.id) && e.id > 0 && toFloat(f[2], &e.amount) && e.amount > 0.0f
                && f[3][0] != '\0' && strlen(f[3]) < sizeof e.category
                && f[4][0] != '\0' && strlen(f[4]) < sizeof e.description
                && toInt(f[5], &e.date.day) && toInt(f[6], &e.date.month)
                && toInt(f[7], &e.date.year) && isValidDate(e.date)
                && f[8][0] != '\0' && strlen(f[8]) < sizeof e.payment) {
                strcpy(e.category, f[3]);
                strcpy(e.description, f[4]);
                strcpy(e.payment, f[8]);
                expenses[expenseCount++] = e;
                if (e.id > maxId) maxId = e.id;
                ok = 1;
            }
        }
        if (ok) loaded++; else skipped++;
    }
    fclose(fp);
    nextId = maxId + 1;
    printf("Loaded %d records from %s", loaded, DATA_FILE);
    if (skipped > 0) printf(" (%d bad lines skipped)", skipped);
    printf(".\n");
}
