#include <ctype.h>
#include <errno.h>
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUPPLIERS 5
#define NAME_SIZE 80
#define EMAIL_SIZE 100
#define PHONE_SIZE 32
#define TOWN_SIZE 80
#define DEPARTMENT_SIZE 80

typedef struct {
    int id;
    char name[NAME_SIZE];
    char department[DEPARTMENT_SIZE];
} Employee;

typedef struct {
    char name[NAME_SIZE];
    char email[EMAIL_SIZE];
    char phone[PHONE_SIZE];
    char town[TOWN_SIZE];
} Supplier;

static void readLine(const char *prompt, char *buffer, size_t size) {
    size_t length;

    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        printf("\nInput ended.\n");
        exit(EXIT_SUCCESS);
    }

    length = strcspn(buffer, "\n");
    if (buffer[length] == '\n') {
        buffer[length] = '\0';
    } else {
        int character;
        while ((character = getchar()) != '\n' && character != EOF) {
        }
    }
}

static int readInteger(const char *prompt, int minimum, int maximum) {
    char input[64];
    char *end;
    long value;

    for (;;) {
        readLine(prompt, input, sizeof(input));
        errno = 0;
        value = strtol(input, &end, 10);
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (end != input && *end == '\0' && errno == 0 &&
            value >= minimum && value <= maximum) {
            return (int)value;
        }
        printf("Enter a number from %d to %d.\n", minimum, maximum);
    }
}

static double readNonNegativeAmount(const char *prompt) {
    char input[128];
    char *end;
    double amount;

    for (;;) {
        readLine(prompt, input, sizeof(input));
        errno = 0;
        amount = strtod(input, &end);
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (end != input && *end == '\0' && errno == 0 &&
            amount >= 0.0 && amount <= DBL_MAX) {
            return amount;
        }
        puts("Enter a valid non-negative amount.");
    }
}

void displayWelcome(void) {
    puts("====================================");
    puts("      MFMS Finance Management");
    puts("====================================");
}

double calculateVAT(double amount, double rate) {
    return amount * rate / 100.0;
}

double calculateSalary(double basicSalary, double allowances, double deductions) {
    return basicSalary + allowances - deductions;
}

double calculateBudget(double income, double expenses) {
    return income - expenses;
}

void displayMenu(void) {
    puts("\nMFMS Menu");
    puts("1. Calculate Salary");
    puts("2. Calculate VAT");
    puts("3. Calculate Budget");
    puts("4. Search Employee");
    puts("5. Supplier Management");
    puts("6. Exit");
}

void searchEmployee(const Employee employees[], size_t employeeCount) {
    char searchName[NAME_SIZE];
    size_t index;

    readLine("Enter employee name: ", searchName, sizeof(searchName));
    for (index = 0; index < employeeCount; index++) {
        if (strcmp(employees[index].name, searchName) == 0) {
            printf("Employee found: ID %d, %s, %s\n",
                   employees[index].id,
                   employees[index].name,
                   employees[index].department);
            return;
        }
    }
    puts("Employee not found.");
}

static void addSupplier(Supplier suppliers[], size_t *supplierCount) {
    Supplier *supplier;

    if (*supplierCount == MAX_SUPPLIERS) {
        puts("The supplier list is full.");
        return;
    }

    supplier = &suppliers[*supplierCount];
    readLine("Supplier name: ", supplier->name, sizeof(supplier->name));
    readLine("Email: ", supplier->email, sizeof(supplier->email));
    readLine("Phone: ", supplier->phone, sizeof(supplier->phone));
    readLine("Town: ", supplier->town, sizeof(supplier->town));
    (*supplierCount)++;
    puts("Supplier added.");
}

static void displaySuppliers(const Supplier suppliers[], size_t supplierCount) {
    size_t index;

    if (supplierCount == 0) {
        puts("No suppliers have been added.");
        return;
    }

    for (index = 0; index < supplierCount; index++) {
        printf("%s | %s | %s | %s\n",
               suppliers[index].name,
               suppliers[index].email,
               suppliers[index].phone,
               suppliers[index].town);
    }
}

static void searchSupplier(const Supplier suppliers[], size_t supplierCount) {
    char searchName[NAME_SIZE];
    size_t index;

    readLine("Enter supplier name: ", searchName, sizeof(searchName));
    for (index = 0; index < supplierCount; index++) {
        if (strcmp(suppliers[index].name, searchName) == 0) {
            printf("Supplier found: %s | %s | %s | %s\n",
                   suppliers[index].name,
                   suppliers[index].email,
                   suppliers[index].phone,
                   suppliers[index].town);
            return;
        }
    }
    puts("Supplier not found.");
}

static void supplierMenu(Supplier suppliers[], size_t *supplierCount) {
    int choice;

    do {
        puts("\nSupplier Management");
        puts("1. Add Supplier");
        puts("2. Display Suppliers");
        puts("3. Search Supplier by Name");
        puts("4. Return to MFMS Menu");
        choice = readInteger("Choose an option: ", 1, 4);

        switch (choice) {
            case 1:
                addSupplier(suppliers, supplierCount);
                break;
            case 2:
                displaySuppliers(suppliers, *supplierCount);
                break;
            case 3:
                searchSupplier(suppliers, *supplierCount);
                break;
            case 4:
                break;
        }
    } while (choice != 4);
}

int main(void) {
    const Employee employees[] = {
        {1001, "Amina Ndeitunga", "Accounts"},
        {1002, "Peter Shikongo", "Human Resources"},
        {1003, "Maria Amutenya", "Operations"}
    };
    Supplier suppliers[MAX_SUPPLIERS] = {0};
    size_t supplierCount = 0;
    int choice;

    displayWelcome();
    do {
        displayMenu();
        choice = readInteger("Choose an option: ", 1, 6);

        switch (choice) {
            case 1: {
                double basicSalary = readNonNegativeAmount("Basic salary: ");
                double allowances = readNonNegativeAmount("Allowances: ");
                double deductions = readNonNegativeAmount("Deductions: ");
                printf("Net salary: %.2f\n",
                       calculateSalary(basicSalary, allowances, deductions));
                break;
            }
            case 2: {
                double amount = readNonNegativeAmount("Amount before VAT: ");
                double rate = readNonNegativeAmount("VAT rate (percent): ");
                double vat = calculateVAT(amount, rate);
                printf("VAT: %.2f\nTotal including VAT: %.2f\n",
                       vat, amount + vat);
                break;
            }
            case 3: {
                double income = readNonNegativeAmount("Total income: ");
                double expenses = readNonNegativeAmount("Total expenses: ");
                double balance = calculateBudget(income, expenses);
                if (balance > 0.0) {
                    printf("Surplus: %.2f\n", balance);
                } else if (balance < 0.0) {
                    printf("Deficit: %.2f\n", -balance);
                } else {
                    puts("The budget is balanced.");
                }
                break;
            }
            case 4:
                searchEmployee(employees, sizeof(employees) / sizeof(employees[0]));
                break;
            case 5:
                supplierMenu(suppliers, &supplierCount);
                break;
            case 6:
                puts("Goodbye.");
                break;
        }
    } while (choice != 6);

    return 0;
}
