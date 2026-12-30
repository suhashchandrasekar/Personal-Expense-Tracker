#ifndef COMMON_H
#define COMMON_H

#define MAX_EXPENSES 500
#define MAX_CATEGORIES 10

typedef struct {
    char name[30];
} Category;

typedef union {
    char cashNote[30];
    char cardLastFour[5];
    char upiReference[40];
} PaymentInfo;

typedef struct {
    int id;
    char date[15];
    char description[100];
    Category category;
    double amount;
    int paymentMode; /* 1 = Cash, 2 = Card, 3 = UPI */
    PaymentInfo payment;
} Expense;

typedef struct {
    Category category;
    double limit;
} Budget;

/* Shared data */
extern Expense expenses[MAX_EXPENSES];
extern Budget budgets[MAX_CATEGORIES];
extern int budgetCount;
extern double monthlyBudget;

/* Module 1: Expense management */
void addExpense(Expense *expenseList, int *count);
void displayExpenses(Expense *expenseList, int count);
int getExpenseCount(void);
int *getExpenseCountAddress(void);
void setExpenseCount(int count);

/* Module 2: Budget management */
void setMonthlyBudget(void);
void manageCategoryBudget(Budget *budgetList, int *count);
void checkBudget(Expense *expenseList, int expenseCount,
                 Budget *budgetList, int count);

/* Module 3: Reports and calculations */
double calculateTotal(Expense *expenseList, int count);
double calculateCategoryTotal(Expense *expenseList, int count,
                              const char *categoryName);
void generateReport(Expense *expenseList, int count);

/* Module 4: File handling */
void saveData(void);
void loadData(void);


#endif
