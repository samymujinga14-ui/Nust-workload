#include "assets.h"

#include "records.h"
#include "utilities.h"

#include <stdio.h>

static int assetIdExists(int id)
{
    size_t index;
    for (index = 0; index < assetCount; index++) {
        if (assets[index].id == id) {
            return 1;
        }
    }
    return 0;
}

void addAsset(void)
{
    Asset asset;

    if (assetCount == MAX_RECORDS) {
        puts("Asset storage is full.");
        return;
    }
    asset.id = readInt("Asset ID: ", 1, 2147483647);
    if (assetIdExists(asset.id)) {
        puts("That asset ID already exists.");
        return;
    }
    readLine("Asset name: ", asset.name, sizeof asset.name);
    asset.value = readDouble("Asset value: ", 0.0);
    readLine("Status: ", asset.status, sizeof asset.status);
    assets[assetCount++] = asset;
    puts("Asset added.");
}

void listAssets(void)
{
    size_t index;

    if (assetCount == 0) {
        puts("No assets are loaded.");
        return;
    }
    puts("\nID    Asset                          Value           Status");
    puts("------------------------------------------------------------");
    for (index = 0; index < assetCount; index++) {
        printf("%-5d %-30s %-15.2f %s\n", assets[index].id, assets[index].name,
               assets[index].value, assets[index].status);
    }
}

void searchAsset(void)
{
    int id = readInt("Asset ID to find: ", 1, 2147483647);
    size_t index;

    for (index = 0; index < assetCount; index++) {
        if (assets[index].id == id) {
            printf("Found: %d | %s | %.2f | %s\n", assets[index].id,
                   assets[index].name, assets[index].value, assets[index].status);
            return;
        }
    }
    puts("Asset not found.");
}
