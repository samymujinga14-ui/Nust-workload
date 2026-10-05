#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUPPLIERS 5
#define NAME_SIZE 80
#define EMAIL_SIZE 100
#define PHONE_SIZE 32
#define TOWN_SIZE 80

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

static int readMenuChoice(void) {
    char input[64];
    char *end;
    long choice;

    for (;;) {
        readLine("Choose an option: ", input, sizeof(input));
        errno = 0;
        choice = strtol(input, &end, 10);
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (end != input && *end == '\0' && errno == 0 && choice >= 1 && choice <= 5) {
            return (int)choice;
        }
        puts("Enter a number from 1 to 5.");
    }
}

static void addSupplier(Supplier suppliers[], size_t *count) {
    Supplier *supplier;

    if (*count == MAX_SUPPLIERS) {
        puts("The supplier list is full.");
        return;
    }

    supplier = &suppliers[*count];
    readLine("Name: ", supplier->name, sizeof(supplier->name));
    readLine("Email: ", supplier->email, sizeof(supplier->email));
    readLine("Phone: ", supplier->phone, sizeof(supplier->phone));
    readLine("Town: ", supplier->town, sizeof(supplier->town));
    (*count)++;
    puts("Supplier added.");
}

static void displaySuppliers(const Supplier suppliers[], size_t count) {
    size_t index;

    if (count == 0) {
        puts("No suppliers have been added.");
        return;
    }

    for (index = 0; index < count; index++) {
        char copiedName[NAME_SIZE];
        char copiedEmail[EMAIL_SIZE];
        char copiedPhone[PHONE_SIZE];
        char copiedTown[TOWN_SIZE];
        char description[256];

        strcpy(copiedName, suppliers[index].name);
        strcpy(copiedEmail, suppliers[index].email);
        strcpy(copiedPhone, suppliers[index].phone);
        strcpy(copiedTown, suppliers[index].town);

        strcpy(description, copiedName);
        strcat(description, " is a supplier based in ");
        strcat(description, copiedTown);
        strcat(description, ".");

        printf("\nSupplier %zu\n", index + 1);
        printf("Name: %s\nEmail: %s\nPhone: %s\nTown: %s\n",
               copiedName, copiedEmail, copiedPhone, copiedTown);
        printf("Description: %s\n", description);
    }
}

static void searchSupplier(const Supplier suppliers[], size_t count) {
    char searchName[NAME_SIZE];
    size_t index;

    if (count == 0) {
        puts("No suppliers have been added.");
        return;
    }

    readLine("Enter the supplier name to search for: ", searchName, sizeof(searchName));
    for (index = 0; index < count; index++) {
        if (strcmp(suppliers[index].name, searchName) == 0) {
            printf("Found: %s | %s | %s | %s\n",
                   suppliers[index].name,
                   suppliers[index].email,
                   suppliers[index].phone,
                   suppliers[index].town);
            return;
        }
    }
    puts("Supplier not found.");
}

static void showStringLengths(const Supplier suppliers[], size_t count) {
    size_t index;

    if (count == 0) {
        puts("No suppliers have been added.");
        return;
    }

    for (index = 0; index < count; index++) {
        printf("%s: name=%zu, email=%zu, town=%zu characters\n",
               suppliers[index].name,
               strlen(suppliers[index].name),
               strlen(suppliers[index].email),
               strlen(suppliers[index].town));
    }
}

int main(void) {
    Supplier suppliers[MAX_SUPPLIERS] = {0};
    size_t supplierCount = 0;
    int choice;

    do {
        puts("\nSupplier Management");
        puts("1. Add Supplier");
        puts("2. Display Supplier(s)");
        puts("3. Search Supplier");
        puts("4. Show String Lengths");
        puts("5. Exit");
        choice = readMenuChoice();

        switch (choice) {
            case 1:
                addSupplier(suppliers, &supplierCount);
                break;
            case 2:
                displaySuppliers(suppliers, supplierCount);
                break;
            case 3:
                searchSupplier(suppliers, supplierCount);
                break;
            case 4:
                showStringLengths(suppliers, supplierCount);
                break;
            case 5:
                puts("Goodbye.");
                break;
        }
    } while (choice != 5);

    return 0;
}
