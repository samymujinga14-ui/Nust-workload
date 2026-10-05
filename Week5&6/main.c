#include <stdio.h>

#define EMPLOYEE_COUNT 50

int main(void) {
    double salaries[EMPLOYEE_COUNT];
    double totalSalary = 0.0;
    double highestSalary = 0.0;
    double lowestSalary = 0.0;
    double averageSalary;
    int i;

    for (i = 0; i < EMPLOYEE_COUNT; ++i) {
        printf("Enter salary for employee %d: ", i + 1);
        scanf("%lf", &salaries[i]);

        totalSalary += salaries[i];

        if (i == 0 || salaries[i] > highestSalary) {
            highestSalary = salaries[i];
        }
        if (i == 0 || salaries[i] < lowestSalary) {
            lowestSalary = salaries[i];
        }
    }

    averageSalary = totalSalary / EMPLOYEE_COUNT;

    printf("\nMunicipal Employee Salary Report\n");
    printf("Total salary:   %.2f\n", totalSalary);
    printf("Average salary: %.2f\n", averageSalary);
    printf("Highest salary: %.2f\n", highestSalary);
    printf("Lowest salary:  %.2f\n", lowestSalary);

    return 0;
}