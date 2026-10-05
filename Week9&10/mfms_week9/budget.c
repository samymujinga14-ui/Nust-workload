#include "budget.h"

#include "records.h"
#include "utilities.h"

#include <stdio.h>

static int budgetIdExists(int id)
{
    size_t index;
    for (index = 0; index < budgetCount; index++) {
        if (budgets[index].id == id) {
            return 1;
        }
    }
    return 0;
}

void addBudget(void)
{
    Budget budget;

    if (budgetCount == MAX_RECORDS) {
        puts("Budget storage is full.");
        return;
    }
    budget.id = readInt("Budget ID: ", 1, 2147483647);
    if (budgetIdExists(budget.id)) {
        puts("That budget ID already exists.");
        return;
    }
    readLine("Department: ", budget.department, sizeof budget.department);
    budget.allocated = readDouble("Amount allocated: ", 0.0);
    budget.spent = readDouble("Amount spent: ", 0.0);
    budgets[budgetCount++] = budget;
    puts("Budget added.");
}

void calculateBudgetBalance(void)
{
    size_t index;

    if (budgetCount == 0) {
        puts("No budgets are loaded.");
        return;
    }
    puts("\nID    Department                     Allocated       Spent           Balance");
    puts("----------------------------------------------------------------------------");
    for (index = 0; index < budgetCount; index++) {
        printf("%-5d %-30s %-15.2f %-15.2f %.2f\n", budgets[index].id,
               budgets[index].department, budgets[index].allocated,
               budgets[index].spent, budgets[index].allocated - budgets[index].spent);
    }
}
