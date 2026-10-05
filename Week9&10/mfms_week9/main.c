#include "assets.h"
#include "budget.h"
#include "employees.h"
#include "reports.h"
#include "storage.h"
#include "suppliers.h"
#include "utilities.h"

#include <stdio.h>

static void showMenu(void)
{
    puts("\n=== MFMS: Modular Finance Management System ===");
    puts(" 1. Add employee          2. List employees");
    puts(" 3. Search employee       4. Add supplier");
    puts(" 5. List suppliers        6. Add asset");
    puts(" 7. List assets           8. Add budget");
    puts(" 9. Calculate balances  10. Employee report");
    puts("11. Budget report       12. Save data");
    puts("13. Load data           14. Backup data");
    puts("15. Save employees (binary)");
    puts("16. Load employees (binary)");
    puts(" 0. Exit");
}

int main(void)
{
    int choice;

    do {
        showMenu();
        choice = readInt("Select an option: ", 0, 18);
        switch (choice) {
        case 1: addEmployee(); break;
        case 2: listEmployees(); break;
        case 3: searchEmployee(); break;
        case 4: addSupplier(); break;
        case 5: listSuppliers(); break;
        case 6: addAsset(); break;
        case 7: listAssets(); break;
        case 8: addBudget(); break;
        case 9: calculateBudgetBalance(); break;
        case 10: employeeReport(); break;
        case 11: budgetReport(); break;
        case 12: (void)saveAllData(); break;
        case 13: (void)loadAllData(); break;
        case 14: (void)backupData(); break;
        case 15: (void)saveEmployeesBinary(); break;
        case 16: (void)loadEmployeesBinary(); break;
        case 17: searchSupplier(); break;
        case 18: searchAsset(); break;
        case 0: puts("Goodbye."); break;
        }
        if (choice != 0) {
            pauseScreen();
        }
    } while (choice != 0);

    return 0;
}
