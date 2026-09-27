#include "mfms.h"

#include <stdio.h>

/* Keep asset records here and provide the asset-specific CRUD menu. */
Asset assets[MAX_RECORDS];
int asset_count = 0;
static int next_asset_id = 1;

static int find_asset(int id) {
    int index;
    for (index = 0; index < asset_count; index++) {
        if (assets[index].id == id) {
            return index;
        }
    }
    return -1;
}

static void add_asset(void) {
    Asset asset;

    if (asset_count >= MAX_RECORDS) {
        printf("Asset list full.\n");
        return;
    }
    if (!read_non_empty("Name: ", asset.name, sizeof(asset.name)) ||
        !read_non_empty("Condition: ", asset.condition, sizeof(asset.condition)) ||
        !read_float("Value: ", &asset.value) ||
        !read_non_empty("Assigned to (department or employee): ", asset.assigned_to,
                        sizeof(asset.assigned_to))) {
        return;
    }
    if (asset.value < 0) {
        printf("Asset value cannot be negative.\n");
        return;
    }
    asset.id = next_asset_id++;
    assets[asset_count++] = asset;
    printf("Asset added with ID %d.\n", asset.id);
}

static void view_assets(void) {
    int index;

    if (asset_count == 0) {
        printf("No assets found.\n");
        return;
    }
    printf("\nAssets\n");
    for (index = 0; index < asset_count; index++) {
        printf("ID: %d | Name: %s | Condition: %s | Value: %.2f | Assigned to: %s\n",
               assets[index].id, assets[index].name, assets[index].condition,
               assets[index].value, assets[index].assigned_to);
    }
}

static void edit_asset(void) {
    int id;
    int index;
    Asset updated;

    if (!read_int("Asset ID to edit: ", &id)) {
        return;
    }
    index = find_asset(id);
    if (index < 0) {
        printf("Asset not found.\n");
        return;
    }
    if (!read_non_empty("New name: ", updated.name, sizeof(updated.name)) ||
        !read_non_empty("New condition: ", updated.condition, sizeof(updated.condition)) ||
        !read_float("New value: ", &updated.value) ||
        !read_non_empty("New assigned to: ", updated.assigned_to,
                        sizeof(updated.assigned_to))) {
        return;
    }
    if (updated.value < 0) {
        printf("Asset value cannot be negative; asset was not changed.\n");
        return;
    }
    updated.id = id;
    assets[index] = updated;
    printf("Asset updated.\n");
}

static void delete_asset(void) {
    int id;
    int index;
    int move;

    if (!read_int("Asset ID to delete: ", &id)) {
        return;
    }
    index = find_asset(id);
    if (index < 0) {
        printf("Asset not found.\n");
        return;
    }
    for (move = index; move < asset_count - 1; move++) {
        assets[move] = assets[move + 1];
    }
    asset_count--;
    printf("Asset deleted.\n");
}

void asset_menu(void) {
    int choice;

    while (1) {
        printf("\nAsset Management\n1. Add\n2. View\n3. Edit\n4. Delete\n5. Back\n");
        if (!read_int("Choose an option: ", &choice)) {
            return;
        }
        switch (choice) {
            case 1: add_asset(); break;
            case 2: view_assets(); break;
            case 3: edit_asset(); break;
            case 4: delete_asset(); break;
            case 5: return;
            default: printf("Invalid choice.\n");
        }
    }
}