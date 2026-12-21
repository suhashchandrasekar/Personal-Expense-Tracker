#include <stdio.h>
#include "common.h"

static void showMenu(void) {
    printf("\n========== PERSONAL EXPENSE TRACKER ==========\n");
    printf("1. Add Expense\n");
    printf("2. View All Expenses\n");
    printf("3. Set Monthly Budget\n");
    printf("4. Set Category Budget\n");
    printf("5. Check Budget Status\n");
    printf("6. Generate Expense Report\n");
    printf("7. Save Data\n");
    printf("0. Save and Exit\n");
    printf("===============================================\n");
    printf("Enter your choice: ");
}

/* File pointers are used to save and retrieve records. */
void saveData(void) {
    FILE *fp = fopen("expenses.dat", "wb");
    int count = getExpenseCount();

    if (fp == NULL) {
        printf("Error: Could not open file for saving.\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(expenses, sizeof(Expense), count, fp);
    fwrite(&budgetCount, sizeof(int), 1, fp);
    fwrite(budgets, sizeof(Budget), budgetCount, fp);
    fwrite(&monthlyBudget, sizeof(double), 1, fp);

    fclose(fp);
    printf("Data saved successfully to expenses.dat\n");
}

void loadData(void) {
    FILE *fp = fopen("expenses.dat", "rb");
    int count = 0;
    int loadedBudgetCount = 0;

    if (fp == NULL) {
        printf("No previous data found. Starting a new record.\n");
        return;
    }

    if (fread(&count, sizeof(int), 1, fp) != 1 ||
        count < 0 || count > MAX_EXPENSES) {
        printf("Saved expense data is invalid.\n");
        fclose(fp);
        return;
    }

    if (fread(expenses, sizeof(Expense), count, fp) != (size_t)count ||
        fread(&loadedBudgetCount, sizeof(int), 1, fp) != 1 ||
        loadedBudgetCount < 0 || loadedBudgetCount > MAX_CATEGORIES) {
        printf("Saved data is incomplete or invalid.\n");
        fclose(fp);
        return;
    }

    if (fread(budgets, sizeof(Budget), loadedBudgetCount, fp) !=
        (size_t)loadedBudgetCount ||
        fread(&monthlyBudget, sizeof(double), 1, fp) != 1) {
        printf("Saved data is incomplete or invalid.\n");
        fclose(fp);
        return;
    }

    setExpenseCount(count);
    budgetCount = loadedBudgetCount;

    fclose(fp);
    printf("Previous data loaded successfully!\n");
}

int main(void) {
    int choice;
    int *countAddress = getExpenseCountAddress();

    loadData();

    do {
        showMenu();

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            printf("Please enter a valid menu number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                addExpense(expenses, countAddress);
                break;
            case 2:
                displayExpenses(expenses, getExpenseCount());
                break;
            case 3:
                setMonthlyBudget();
                break;
            case 4:
                manageCategoryBudget(budgets, &budgetCount);
                break;
            case 5:
                checkBudget(expenses, getExpenseCount(), budgets, budgetCount);
                break;
            case 6:
                generateReport(expenses, getExpenseCount());
                break;
            case 7:
                saveData();
                break;
            case 0:
                saveData();
                printf("Thank you for using Personal Expense Tracker!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}
