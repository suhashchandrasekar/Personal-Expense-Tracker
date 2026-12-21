#include <stdio.h>
#include <string.h>
#include "common.h"

Budget budgets[MAX_CATEGORIES];
int budgetCount = 0;
double monthlyBudget = 0.0; /* shared budget setting, accessed using extern */

static void readCategory(char *name, int size) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
    if (fgets(name, size, stdin) != NULL) {
        name[strcspn(name, "\n")] = '\0';
    }
}

void setMonthlyBudget(void) {
    double amount;

    printf("\nEnter your total monthly budget (Rs.): ");
    if (scanf("%lf", &amount) != 1 || amount < 0) {
        printf("Invalid budget amount.\n");
        return;
    }

    monthlyBudget = amount;
    printf("Monthly budget updated successfully!\n");
}

void manageCategoryBudget(Budget *budgetList, int *count) {
    char name[30];
    double limit;
    int i;

    if (*count >= MAX_CATEGORIES) {
        printf("\nMaximum number of category budgets reached.\n");
        return;
    }

    printf("\nEnter category name: ");
    readCategory(name, sizeof(name));

    for (i = 0; i < *count; i++) {
        if (strcmp(budgetList[i].category.name, name) == 0) {
            printf("Enter revised budget for %s (Rs.): ", name);
            if (scanf("%lf", &budgetList[i].limit) == 1 &&
                budgetList[i].limit >= 0) {
                printf("Category budget updated.\n");
            } else {
                printf("Invalid amount.\n");
            }
            return;
        }
    }

    printf("Enter budget limit for %s (Rs.): ", name);
    if (scanf("%lf", &limit) != 1 || limit < 0) {
        printf("Invalid amount.\n");
        return;
    }

    strcpy(budgetList[*count].category.name, name);
    budgetList[*count].limit = limit;
    (*count)++;

    printf("Category budget added successfully!\n");
}

void checkBudget(Expense *expenseList, int expenseCount,
                 Budget *budgetList, int count) {
    int i, j;
    double categoryTotal;

    printf("\n--------------- BUDGET STATUS ---------------\n");
    if (monthlyBudget > 0) {
        double total = 0.0;
        for (i = 0; i < expenseCount; i++) {
            total += expenseList[i].amount;
        }

        printf("Monthly budget : Rs. %.2f\n", monthlyBudget);
        printf("Total spent    : Rs. %.2f\n", total);
        printf("Remaining      : Rs. %.2f\n", monthlyBudget - total);

        if (total > monthlyBudget)
            printf("WARNING: Monthly budget exceeded!\n");
        else
            printf("You are within your monthly budget.\n");
    } else {
        printf("Monthly budget has not been set.\n");
    }

    for (i = 0; i < count; i++) {
        categoryTotal = 0.0;
        for (j = 0; j < expenseCount; j++) {
            if (strcmp(expenseList[j].category.name,
                       budgetList[i].category.name) == 0) {
                categoryTotal += expenseList[j].amount;
            }
        }

        printf("\n%s: Spent Rs. %.2f / Budget Rs. %.2f\n",
               budgetList[i].category.name,
               categoryTotal, budgetList[i].limit);

        if (categoryTotal > budgetList[i].limit)
            printf("  Warning: Category budget exceeded.\n");
        else
            printf("  Category budget is within limit.\n");
    }
}
