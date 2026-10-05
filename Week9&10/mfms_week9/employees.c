#include "employees.h"

#include "records.h"
#include "utilities.h"

#include <stdio.h>
#include <string.h>

static int employeeIdExists(int id)
{
    size_t index;
    for (index = 0; index < employeeCount; index++) {
        if (employees[index].id == id) {
            return 1;
        }
    }
    return 0;
}

void addEmployee(void)
{
    Employee employee;

    if (employeeCount == MAX_RECORDS) {
        puts("Employee storage is full.");
        return;
    }
    employee.id = readInt("Employee ID: ", 1, 2147483647);
    if (employeeIdExists(employee.id)) {
        puts("That employee ID already exists.");
        return;
    }
    readLine("Name: ", employee.name, sizeof employee.name);
    readLine("Role: ", employee.role, sizeof employee.role);
    employee.salary = readDouble("Monthly salary: ", 0.0);
    employees[employeeCount++] = employee;
    puts("Employee added.");
}

void listEmployees(void)
{
    size_t index;

    if (employeeCount == 0) {
        puts("No employees are loaded.");
        return;
    }
    puts("\nID    Name                           Role                         Salary");
    puts("--------------------------------------------------------------------------");
    for (index = 0; index < employeeCount; index++) {
        printf("%-5d %-30s %-28s %.2f\n", employees[index].id,
               employees[index].name, employees[index].role, employees[index].salary);
    }
}

void searchEmployee(void)
{
    int id = readInt("Employee ID to find: ", 1, 2147483647);
    size_t index;

    for (index = 0; index < employeeCount; index++) {
        if (employees[index].id == id) {
            printf("Found: %d | %s | %s | %.2f\n", employees[index].id,
                   employees[index].name, employees[index].role, employees[index].salary);
            return;
        }
    }
    puts("Employee not found.");
}
