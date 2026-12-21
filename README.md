# Personal Expense and Budget Tracking System

## Project Overview

A menu-driven C mini project that records daily expenses, categorizes spending, manages monthly budgets, calculates savings and generates expense reports.

## Team Division

| Member | Module | File |
| --- | --- | --- |
| Member 1 | Expense Management | expense.c |
| Member 2 | Budget Management | budget.c |
| Member 3 | Reports and Calculations | report.c |
| Member 4 | Main Program and Integration | main.c |

All members coordinate using `common.h`, which contains shared structures, variables and function declarations.

## Features

- Add and view daily expenses.
- Categorize expenses.
- Record Cash, Card and UPI payment information.
- Set monthly and category-wise budgets.
- Check budget limits.
- Calculate total expenditure.
- Calculate category-wise expenditure.
- Calculate remaining balance.
- Generate expense reports.
- Save and retrieve records using file handling.

## C Concepts Implemented

| Concept | Implementation |
| --- | --- |
| Arrays | Expense and budget records |
| Functions | addExpense(), calculateTotal(), checkBudget(), generateReport() |
| Pointers | Passing arrays and counts to functions |
| Structures | Expense, Budget and Category |
| Union | Alternative payment information |
| File pointers | Saving and retrieving records |
| static | Expense count |
| register | Report iteration |
| auto | Temporary calculations |
| extern | Shared monthly budget |

## Project Structure

``` text
Personal-Expense-Tracker/
├── main.c
├── expense.c
├── budget.c
├── report.c
├── common.h
├── README.md
└── expenses.dat
```

## Requirements

- GCC compiler
- VS Code or any C IDE
- Windows, Linux or macOS

## Compilation

``` bash
gcc -std=c11 -Wall -Wextra main.c expense.c budget.c report.c -o expense_tracker
```

Run on Windows:

``` bash
expense_tracker.exe
```

Run on Linux/macOS:

``` bash
./expense_tracker
```

## GitHub Collaboration

1. One member creates a GitHub repository.
2. Invite the remaining three members through Settings → Collaborators.
3. All members accept the invitation.
4. Clone the repository:

``` bash
git clone https://github.com/suhashchandrasekar/Personal-Expense-Tracker.git
```

5. Each member works on their assigned module.
6. Pull the latest changes before starting work.
7. Commit and push changes:

``` bash
git add .
git commit -m "Add expense management module"
git push
```

8. Review and integrate all modules into the main branch.

## Future Enhancements

- Edit and delete expenses.
- Monthly filtering.
- Export reports to CSV.
- Graphical expense charts.

## Team Members

- Member 1 – Expense Management
- Member 2 – Budget Management
- Member 3 – Reports and Calculations
- Member 4 – Main Program and Integration
