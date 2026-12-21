#include <stdio.h>
#include <string.h>
#include "common.h"

Expense expenses[MAX_EXPENSES];
static int expenseCount = 0; /* static: retains its value within this file */

static void readText(char *text, int size) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    }
}

int getExpenseCount(void) {
    return expenseCount;
}

int *getExpenseCountAddress(void) {
    return &expenseCount;
}

void setExpenseCount(int count) {
    if (count >= 0 && count <= MAX_EXPENSES) {
        expenseCount = count;
    }
}

void addExpense(Expense *expenseList, int *count) {
    Expense newExpense;

    if (*count >= MAX_EXPENSES) {
        printf("\nExpense storage is full.\n");
        return;
    }

    newExpense.id = *count + 1;

    printf("\nEnter date (DD-MM-YYYY): ");
    readText(newExpense.date, sizeof(newExpense.date));

    printf("Enter description: ");
    if (fgets(newExpense.description, sizeof(newExpense.description), stdin) != NULL) {
        newExpense.description[strcspn(newExpense.description, "\n")] = '\0';
    }

    printf("Enter category (Food/Travel/Shopping/Education/Other): ");
    if (fgets(newExpense.category.name, sizeof(newExpense.category.name), stdin) != NULL) {
        newExpense.category.name[strcspn(newExpense.category.name, "\n")] = '\0';
    }

    printf("Enter amount: Rs. ");
    if (scanf("%lf", &newExpense.amount) != 1 || newExpense.amount <= 0) {
        printf("Invalid amount. Expense was not added.\n");
        *count = *count;
        return;
    }

    printf("Payment method (1-Cash, 2-Card, 3-UPI): ");
    if (scanf("%d", &newExpense.paymentMode) != 1 ||
        newExpense.paymentMode < 1 || newExpense.paymentMode > 3) {
        printf("Invalid payment method. Expense was not added.\n");
        return;
    }

    if (newExpense.paymentMode == 1) {
        printf("Enter cash note (optional, type - if none): ");
        readText(newExpense.payment.cashNote, sizeof(newExpense.payment.cashNote));
    } else if (newExpense.paymentMode == 2) {
        printf("Enter last 4 digits of card: ");
        readText(newExpense.payment.cardLastFour, sizeof(newExpense.payment.cardLastFour));
    } else {
        printf("Enter UPI transaction reference: ");
        readText(newExpense.payment.upiReference, sizeof(newExpense.payment.upiReference));
    }

    expenseList[*count] = newExpense;
    (*count)++;
    expenseCount = *count;

    printf("\nExpense added successfully!\n");
}

void displayExpenses(Expense *expenseList, int count) {
    int i;

    if (count == 0) {
        printf("\nNo expenses recorded yet.\n");
        return;
    }

    printf("\n---------------- EXPENSE HISTORY ----------------\n");
    printf("%-5s %-12s %-20s %-15s %-10s %-8s\n",
           "ID", "Date", "Description", "Category", "Amount", "Payment");
    printf("--------------------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        const char *method = "Cash";
        if (expenseList[i].paymentMode == 2) method = "Card";
        if (expenseList[i].paymentMode == 3) method = "UPI";

        printf("%-5d %-12s %-20.20s %-15.15s Rs.%-7.2f %-8s\n",
               expenseList[i].id,
               expenseList[i].date,
               expenseList[i].description,
               expenseList[i].category.name,
               expenseList[i].amount,
               method);
    }
}
