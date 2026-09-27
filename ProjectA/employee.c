#include "mfms.h"

#include <stdio.h>
#include <string.h>

Employee employees[MAX_RECORDS];
int employee_count = 0;
static int next_employee_id = 1;

static int find_employee(int id) {
    int index;
    for (index = 0; index < employee_count; index++) {
        if (employees[index].id == id) {
            return index;
        }
    }
    return -1;
}

static void add_employee(void) {
    Employee employee;

    if (employee_count >= MAX_RECORDS) {
        printf("Employee list full.\n");
        return;
    }
    if (!read_non_empty("Name: ", employee.name, sizeof(employee.name)) ||
        !read_non_empty("Position: ", employee.position, sizeof(employee.position)) ||
        !read_float("Salary: ", &employee.salary)) {
        return;
    }
    if (employee.salary < 0) {
        printf("Salary cannot be negative.\n");
        return;
    }

    /* IDs are never reused, even after an employee is deleted. */
    employee.id = next_employee_id++;
    employees[employee_count++] = employee;
    printf("Employee added with ID %d.\n", employee.id);
}

static void view_employees(void) {
    int index;

    if (employee_count == 0) {
        printf("No employees found.\n");
        return;
    }
    printf("\nEmployees\n");
    for (index = 0; index < employee_count; index++) {
        printf("ID: %d | Name: %s | Position: %s | Salary: %.2f\n",
               employees[index].id, employees[index].name,
               employees[index].position, employees[index].salary);
    }
}

static void edit_employee(void) {
    int id;
    int index;
    Employee updated;

    if (!read_int("Employee ID to edit: ", &id)) {
        return;
    }
    index = find_employee(id);
    if (index < 0) {
        printf("Employee not found.\n");
        return;
    }
    if (!read_non_empty("New name: ", updated.name, sizeof(updated.name)) ||
        !read_non_empty("New position: ", updated.position, sizeof(updated.position)) ||
        !read_float("New salary: ", &updated.salary)) {
        return;
    }
    if (updated.salary < 0) {
        printf("Salary cannot be negative; employee was not changed.\n");
        return;
    }

    updated.id = id;
    employees[index] = updated;
    printf("Employee updated.\n");
}

static void delete_employee(void) {
    int id;
    int index;
    int move;

    if (!read_int("Employee ID to delete: ", &id)) {
        return;
    }
    index = find_employee(id);
    if (index < 0) {
        printf("Employee not found.\n");
        return;
    }
    for (move = index; move < employee_count - 1; move++) {
        employees[move] = employees[move + 1];
    }
    employee_count--;
    printf("Employee deleted.\n");
}

void employee_menu(void) {
    int choice;

    while (1) {
        printf("\nEmployee Management\n1. Add\n2. View\n3. Edit\n4. Delete\n5. Back\n");
        if (!read_int("Choose an option: ", &choice)) {
            return;
        }
        switch (choice) {
            case 1: add_employee(); break;
            case 2: view_employees(); break;
            case 3: edit_employee(); break;
            case 4: delete_employee(); break;
            case 5: return;
            default: printf("Invalid choice.\n");
        }
    }
}