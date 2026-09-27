#include "mfms.h"

#include <stdio.h>

/* Keep department allocations and expense totals in the budget module. */
Budget budgets[MAX_RECORDS];
int budget_count = 0;
static int next_budget_id = 1;

static int find_budget(int id) {
    int index;
    for (index = 0; index < budget_count; index++) {
        if (budgets[index].id == id) {
            return index;
        }
    }
    return -1;
}

static void add_budget(void) {
    Budget budget;

    if (budget_count >= MAX_RECORDS) {
        printf("Budget list full.\n");
        return;
    }
    if (!read_non_empty("Department: ", budget.department, sizeof(budget.department)) ||
        !read_float("Allocated amount: ", &budget.allocated_amount)) {
        return;
    }
    if (budget.allocated_amount < 0) {
        printf("Allocated amount cannot be negative.\n");
        return;
    }
    budget.id = next_budget_id++;
    budget.spent_amount = 0;
    budgets[budget_count++] = budget;
    printf("Budget added with ID %d.\n", budget.id);
}

static void record_expense(void) {
    int id;
    int index;
    float expense;

    if (!read_int("Budget ID: ", &id)) {
        return;
    }
    index = find_budget(id);
    if (index < 0) {
        printf("Budget not found.\n");
        return;
    }
    if (!read_float("Expense amount: ", &expense)) {
        return;
    }
    if (expense < 0) {
        printf("Expense cannot be negative.\n");
        return;
    }
    if (budgets[index].spent_amount + expense > budgets[index].allocated_amount) {
        printf("Warning: this expense exceeds the allocated budget.\n");
    }
    budgets[index].spent_amount += expense;
    printf("Expense recorded.\n");
}

static void view_budgets(void) {
    int index;

    if (budget_count == 0) {
        printf("No budgets found.\n");
        return;
    }
    printf("\nBudgets\n");
    for (index = 0; index < budget_count; index++) {
        printf("ID: %d | Department: %s | Allocated: %.2f | Spent: %.2f | Remaining: %.2f\n",
               budgets[index].id, budgets[index].department,
               budgets[index].allocated_amount, budgets[index].spent_amount,
               budgets[index].allocated_amount - budgets[index].spent_amount);
    }
}

static void edit_budget(void) {
    int id;
    int index;
    char department[TEXT_LENGTH];
    float allocated_amount;

    if (!read_int("Budget ID to edit: ", &id)) {
        return;
    }
    index = find_budget(id);
    if (index < 0) {
        printf("Budget not found.\n");
        return;
    }
    if (!read_non_empty("New department: ", department, sizeof(department)) ||
        !read_float("New allocated amount: ", &allocated_amount)) {
        return;
    }
    if (allocated_amount < 0) {
        printf("Allocated amount cannot be negative; budget was not changed.\n");
        return;
    }

    /* Editing a budget keeps its recorded spending history. */
    if (allocated_amount < budgets[index].spent_amount) {
        printf("Warning: the new allocation is less than the amount already spent.\n");
    }
    snprintf(budgets[index].department, sizeof(budgets[index].department), "%s", department);
    budgets[index].allocated_amount = allocated_amount;
    printf("Budget updated.\n");
}

static void delete_budget(void) {
    int id;
    int index;
    int move;

    if (!read_int("Budget ID to delete: ", &id)) {
        return;
    }
    index = find_budget(id);
    if (index < 0) {
        printf("Budget not found.\n");
        return;
    }
    for (move = index; move < budget_count - 1; move++) {
        budgets[move] = budgets[move + 1];
    }
    budget_count--;
    printf("Budget deleted.\n");
}

void budget_menu(void) {
    int choice;

    while (1) {
        printf("\nBudget Management\n1. Add budget\n2. Record expense\n3. View budgets\n4. Edit budget\n5. Delete budget\n6. Back\n");
        if (!read_int("Choose an option: ", &choice)) {
            return;
        }
        switch (choice) {
            case 1: add_budget(); break;
            case 2: record_expense(); break;
            case 3: view_budgets(); break;
            case 4: edit_budget(); break;
            case 5: delete_budget(); break;
            case 6: return;
            default: printf("Invalid choice.\n");
        }
    }
}