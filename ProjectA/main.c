#include <stdio.h>
#include "mfms.h"

/* Connect the separate management modules through the program's main menu. */
int main(void) {
    int choice;

    printf("NUST Facilities Management System\n");
    while (1) {
        printf("\nMain Menu\n");
        printf("1. Employee Management\n");
        printf("2. Budget Management\n");
        printf("3. Supplier Management\n");
        printf("4. Asset Management\n");
        printf("5. Reports\n");
        printf("6. Exit\n");

        if (!read_int("Choose an option: ", &choice)) {
            break;
        }

        switch (choice) {
            case 1:
                employee_menu();
                break;
            case 2:
                budget_menu();
                break;
            case 3:
                supplier_menu();
                break;
            case 4:
                asset_menu();
                break;
            case 5:
                reports_menu();
                break;
            case 6:
                printf("Goodbye.\n");
                return 0;
            default:
                printf("Invalid choice, try again.\n");
        }
    }

    printf("\nInput ended. Goodbye.\n");
    return 0;
}