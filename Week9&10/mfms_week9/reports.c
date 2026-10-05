#include "reports.h"

#include "records.h"

#include <stdio.h>

void employeeReport(void)
{
    size_t index;
    double totalSalary = 0.0;

    for (index = 0; index < employeeCount; index++) {
        totalSalary += employees[index].salary;
    }
    puts("\nEmployee Report");
    printf("Record counts: employees %zu, suppliers %zu, assets %zu, budgets %zu\n",
           employeeCount, supplierCount, assetCount, budgetCount);
    printf("Combined monthly payroll: %.2f\n", totalSalary);
    if (employeeCount > 0) {
        printf("Average monthly salary: %.2f\n", totalSalary / employeeCount);
    }
}

void budgetReport(void)
{
    size_t index;
    double totalAllocated = 0.0;
    double totalSpent = 0.0;

    for (index = 0; index < budgetCount; index++) {
        totalAllocated += budgets[index].allocated;
        totalSpent += budgets[index].spent;
    }
    puts("\nBudget Report");
    printf("Budget records: %zu\n", budgetCount);
    printf("Total allocated: %.2f\n", totalAllocated);
    printf("Total spent: %.2f\n", totalSpent);
    printf("Remaining balance: %.2f\n", totalAllocated - totalSpent);
}
