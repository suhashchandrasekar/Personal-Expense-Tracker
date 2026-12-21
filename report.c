#include <stdio.h>
#include <string.h>
#include "common.h"

double calculateTotal(Expense *expenseList, int count) {
    auto double total = 0.0; /* auto: local temporary calculation */
    register int i;           /* register: frequently used loop counter */

    for (i = 0; i < count; i++) {
        total += expenseList[i].amount;
    }
    return total;
}

double calculateCategoryTotal(Expense *expenseList, int count,
                              const char *categoryName) {
    double total = 0.0;
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(expenseList[i].category.name, categoryName) == 0) {
            total += expenseList[i].amount;
        }
    }
    return total;
}

void generateReport(Expense *expenseList, int count) {
    int i, j;
    int alreadyPrinted;
    double total;
    extern double monthlyBudget; /* extern: shared variable defined in budget.c */

    printf("\n=============== MONTHLY EXPENSE REPORT ===============\n");

    total = calculateTotal(expenseList, count);
    printf("Number of expenses : %d\n", count);
    printf("Total expenditure : Rs. %.2f\n", total);

    if (monthlyBudget > 0) {
        printf("Monthly budget     : Rs. %.2f\n", monthlyBudget);
        printf("Savings / Balance  : Rs. %.2f\n", monthlyBudget - total);
        if (total > monthlyBudget)
            printf("Status             : Budget exceeded\n");
        else
            printf("Status             : Within budget\n");
    } else {
        printf("Monthly budget     : Not set\n");
    }

    printf("\nCategory-wise expenditure:\n");
    if (count == 0) {
        printf("No expense data available.\n");
    }

    for (i = 0; i < count; i++) {
        alreadyPrinted = 0;

        for (j = 0; j < i; j++) {
            if (strcmp(expenseList[i].category.name,
                       expenseList[j].category.name) == 0) {
                alreadyPrinted = 1;
                break;
            }
        }

        if (!alreadyPrinted) {
            printf("%-18s Rs. %.2f\n",
                   expenseList[i].category.name,
                   calculateCategoryTotal(expenseList, count,
                                          expenseList[i].category.name));
        }
    }

    printf("======================================================\n");
}
