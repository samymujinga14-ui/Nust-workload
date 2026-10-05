#include "suppliers.h"

#include "records.h"
#include "utilities.h"

#include <stdio.h>

static int supplierIdExists(int id)
{
    size_t index;
    for (index = 0; index < supplierCount; index++) {
        if (suppliers[index].id == id) {
            return 1;
        }
    }
    return 0;
}

void addSupplier(void)
{
    Supplier supplier;

    if (supplierCount == MAX_RECORDS) {
        puts("Supplier storage is full.");
        return;
    }
    supplier.id = readInt("Supplier ID: ", 1, 2147483647);
    if (supplierIdExists(supplier.id)) {
        puts("That supplier ID already exists.");
        return;
    }
    readLine("Supplier name: ", supplier.name, sizeof supplier.name);
    readLine("Contact person: ", supplier.contact, sizeof supplier.contact);
    readLine("Phone: ", supplier.phone, sizeof supplier.phone);
    suppliers[supplierCount++] = supplier;
    puts("Supplier added.");
}

void listSuppliers(void)
{
    size_t index;

    if (supplierCount == 0) {
        puts("No suppliers are loaded.");
        return;
    }
    puts("\nID    Supplier                       Contact                        Phone");
    puts("--------------------------------------------------------------------------");
    for (index = 0; index < supplierCount; index++) {
        printf("%-5d %-30s %-30s %s\n", suppliers[index].id,
               suppliers[index].name, suppliers[index].contact, suppliers[index].phone);
    }
}

void searchSupplier(void)
{
    int id = readInt("Supplier ID to find: ", 1, 2147483647);
    size_t index;

    for (index = 0; index < supplierCount; index++) {
        if (suppliers[index].id == id) {
            printf("Found: %d | %s | %s | %s\n", suppliers[index].id,
                   suppliers[index].name, suppliers[index].contact, suppliers[index].phone);
            return;
        }
    }
    puts("Supplier not found.");
}
