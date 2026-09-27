#include "mfms.h"

#include <stdio.h>

/* Keep supplier records here and provide the supplier-specific CRUD menu. */
Supplier suppliers[MAX_RECORDS];
int supplier_count = 0;
static int next_supplier_id = 1;

static int find_supplier(int id) {
    int index;
    for (index = 0; index < supplier_count; index++) {
        if (suppliers[index].id == id) {
            return index;
        }
    }
    return -1;
}

static void add_supplier(void) {
    Supplier supplier;

    if (supplier_count >= MAX_RECORDS) {
        printf("Supplier list full.\n");
        return;
    }
    if (!read_non_empty("Name: ", supplier.name, sizeof(supplier.name)) ||
        !read_non_empty("Contact: ", supplier.contact, sizeof(supplier.contact)) ||
        !read_non_empty("Goods supplied: ", supplier.goods_supplied,
                        sizeof(supplier.goods_supplied))) {
        return;
    }
    supplier.id = next_supplier_id++;
    suppliers[supplier_count++] = supplier;
    printf("Supplier added with ID %d.\n", supplier.id);
}

static void view_suppliers(void) {
    int index;

    if (supplier_count == 0) {
        printf("No suppliers found.\n");
        return;
    }
    printf("\nSuppliers\n");
    for (index = 0; index < supplier_count; index++) {
        printf("ID: %d | Name: %s | Contact: %s | Goods: %s\n",
               suppliers[index].id, suppliers[index].name,
               suppliers[index].contact, suppliers[index].goods_supplied);
    }
}

static void edit_supplier(void) {
    int id;
    int index;
    Supplier updated;

    if (!read_int("Supplier ID to edit: ", &id)) {
        return;
    }
    index = find_supplier(id);
    if (index < 0) {
        printf("Supplier not found.\n");
        return;
    }
    if (!read_non_empty("New name: ", updated.name, sizeof(updated.name)) ||
        !read_non_empty("New contact: ", updated.contact, sizeof(updated.contact)) ||
        !read_non_empty("New goods supplied: ", updated.goods_supplied,
                        sizeof(updated.goods_supplied))) {
        return;
    }
    updated.id = id;
    suppliers[index] = updated;
    printf("Supplier updated.\n");
}

static void delete_supplier(void) {
    int id;
    int index;
    int move;

    if (!read_int("Supplier ID to delete: ", &id)) {
        return;
    }
    index = find_supplier(id);
    if (index < 0) {
        printf("Supplier not found.\n");
        return;
    }
    for (move = index; move < supplier_count - 1; move++) {
        suppliers[move] = suppliers[move + 1];
    }
    supplier_count--;
    printf("Supplier deleted.\n");
}

void supplier_menu(void) {
    int choice;

    while (1) {
        printf("\nSupplier Management\n1. Add\n2. View\n3. Edit\n4. Delete\n5. Back\n");
        if (!read_int("Choose an option: ", &choice)) {
            return;
        }
        switch (choice) {
            case 1: add_supplier(); break;
            case 2: view_suppliers(); break;
            case 3: edit_supplier(); break;
            case 4: delete_supplier(); break;
            case 5: return;
            default: printf("Invalid choice.\n");
        }
    }
}