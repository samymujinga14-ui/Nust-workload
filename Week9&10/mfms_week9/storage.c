#include "storage.h"

#include "records.h"

#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#define MAKE_DIRECTORY(path) _mkdir(path)
#else
#include <sys/stat.h>
#define MAKE_DIRECTORY(path) mkdir(path, 0777)
#endif

#define EMPLOYEES_FILE "data/employees.txt"
#define SUPPLIERS_FILE "data/suppliers.txt"
#define ASSETS_FILE "data/assets.txt"
#define BUDGETS_FILE "data/budgets.txt"
#define EMPLOYEES_BINARY_FILE "data/employees.bin"

static int ensureDirectory(const char *path)
{
    if (MAKE_DIRECTORY(path) == 0 || errno == EEXIST) {
        return 1;
    }
    perror(path);
    return 0;
}

static int finishLine(FILE *file, char *line, size_t lineSize)
{
    size_t length = strlen(line);
    int character;

    if (length > 0 && line[length - 1] == '\n') {
        line[length - 1] = '\0';
        return 1;
    }
    if (feof(file)) {
        return 1;
    }
    while ((character = fgetc(file)) != '\n' && character != EOF) {
    }
    (void)lineSize;
    return 0;
}

static int hasTrailingCharacters(const char *line, int consumed)
{
    if (consumed < 0) {
        return 1;
    }
    return line[consumed] != '\0';
}

static int uniqueEmployeeId(const Employee *items, size_t count, int id)
{
    size_t index;
    for (index = 0; index < count; index++) {
        if (items[index].id == id) {
            return 0;
        }
    }
    return 1;
}

static int uniqueSupplierId(const Supplier *items, size_t count, int id)
{
    size_t index;
    for (index = 0; index < count; index++) {
        if (items[index].id == id) {
            return 0;
        }
    }
    return 1;
}

static int uniqueAssetId(const Asset *items, size_t count, int id)
{
    size_t index;
    for (index = 0; index < count; index++) {
        if (items[index].id == id) {
            return 0;
        }
    }
    return 1;
}

static int uniqueBudgetId(const Budget *items, size_t count, int id)
{
    size_t index;
    for (index = 0; index < count; index++) {
        if (items[index].id == id) {
            return 0;
        }
    }
    return 1;
}

static int saveEmployeesText(void)
{
    FILE *file = fopen(EMPLOYEES_FILE, "w");
    size_t index;

    if (file == NULL) {
        perror(EMPLOYEES_FILE);
        return 0;
    }
    for (index = 0; index < employeeCount; index++) {
        if (fprintf(file, "%d|%s|%s|%.17g\n", employees[index].id,
                    employees[index].name, employees[index].role,
                    employees[index].salary) < 0) {
            perror(EMPLOYEES_FILE);
            fclose(file);
            return 0;
        }
    }
    if (fclose(file) != 0) {
        perror(EMPLOYEES_FILE);
        return 0;
    }
    return 1;
}

static int saveSuppliersText(void)
{
    FILE *file = fopen(SUPPLIERS_FILE, "w");
    size_t index;

    if (file == NULL) {
        perror(SUPPLIERS_FILE);
        return 0;
    }
    for (index = 0; index < supplierCount; index++) {
        if (fprintf(file, "%d|%s|%s|%s\n", suppliers[index].id,
                    suppliers[index].name, suppliers[index].contact,
                    suppliers[index].phone) < 0) {
            perror(SUPPLIERS_FILE);
            fclose(file);
            return 0;
        }
    }
    if (fclose(file) != 0) {
        perror(SUPPLIERS_FILE);
        return 0;
    }
    return 1;
}

static int saveAssetsText(void)
{
    FILE *file = fopen(ASSETS_FILE, "w");
    size_t index;

    if (file == NULL) {
        perror(ASSETS_FILE);
        return 0;
    }
    for (index = 0; index < assetCount; index++) {
        if (fprintf(file, "%d|%s|%.17g|%s\n", assets[index].id,
                    assets[index].name, assets[index].value,
                    assets[index].status) < 0) {
            perror(ASSETS_FILE);
            fclose(file);
            return 0;
        }
    }
    if (fclose(file) != 0) {
        perror(ASSETS_FILE);
        return 0;
    }
    return 1;
}

static int saveBudgetsText(void)
{
    FILE *file = fopen(BUDGETS_FILE, "w");
    size_t index;

    if (file == NULL) {
        perror(BUDGETS_FILE);
        return 0;
    }
    for (index = 0; index < budgetCount; index++) {
        if (fprintf(file, "%d|%s|%.17g|%.17g\n", budgets[index].id,
                    budgets[index].department, budgets[index].allocated,
                    budgets[index].spent) < 0) {
            perror(BUDGETS_FILE);
            fclose(file);
            return 0;
        }
    }
    if (fclose(file) != 0) {
        perror(BUDGETS_FILE);
        return 0;
    }
    return 1;
}

static int loadEmployeesText(void)
{
    Employee loaded[MAX_RECORDS];
    size_t count = 0;
    size_t malformed = 0;
    char line[512];
    FILE *file = fopen(EMPLOYEES_FILE, "r");

    if (file == NULL) {
        perror(EMPLOYEES_FILE);
        return 0;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        Employee item;
        int consumed = -1;
        int fields;
        if (!finishLine(file, line, sizeof line)) {
            malformed++;
            continue;
        }
        fields = sscanf(line, "%d|%63[^|]|%47[^|]|%lf%n", &item.id,
                        item.name, item.role, &item.salary, &consumed);
        if (fields != 4 || hasTrailingCharacters(line, consumed) || item.id <= 0 ||
            !isfinite(item.salary) || item.salary < 0.0 || count == MAX_RECORDS ||
            !uniqueEmployeeId(loaded, count, item.id)) {
            malformed++;
            continue;
        }
        loaded[count++] = item;
    }
    if (ferror(file)) {
        perror(EMPLOYEES_FILE);
        fclose(file);
        return 0;
    }
    fclose(file);
    memcpy(employees, loaded, count * sizeof loaded[0]);
    employeeCount = count;
    printf("Loaded %zu employee record(s); skipped %zu malformed row(s).\n", count, malformed);
    return 1;
}

static int loadSuppliersText(void)
{
    Supplier loaded[MAX_RECORDS];
    size_t count = 0;
    size_t malformed = 0;
    char line[512];
    FILE *file = fopen(SUPPLIERS_FILE, "r");

    if (file == NULL) {
        perror(SUPPLIERS_FILE);
        return 0;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        Supplier item;
        int consumed = -1;
        int fields;
        if (!finishLine(file, line, sizeof line)) {
            malformed++;
            continue;
        }
        fields = sscanf(line, "%d|%63[^|]|%63[^|]|%31[^|]%n", &item.id,
                        item.name, item.contact, item.phone, &consumed);
        if (fields != 4 || hasTrailingCharacters(line, consumed) || item.id <= 0 ||
            count == MAX_RECORDS || !uniqueSupplierId(loaded, count, item.id)) {
            malformed++;
            continue;
        }
        loaded[count++] = item;
    }
    if (ferror(file)) {
        perror(SUPPLIERS_FILE);
        fclose(file);
        return 0;
    }
    fclose(file);
    memcpy(suppliers, loaded, count * sizeof loaded[0]);
    supplierCount = count;
    printf("Loaded %zu supplier record(s); skipped %zu malformed row(s).\n", count, malformed);
    return 1;
}

static int loadAssetsText(void)
{
    Asset loaded[MAX_RECORDS];
    size_t count = 0;
    size_t malformed = 0;
    char line[512];
    FILE *file = fopen(ASSETS_FILE, "r");

    if (file == NULL) {
        perror(ASSETS_FILE);
        return 0;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        Asset item;
        int consumed = -1;
        int fields;
        if (!finishLine(file, line, sizeof line)) {
            malformed++;
            continue;
        }
        fields = sscanf(line, "%d|%63[^|]|%lf|%31[^|]%n", &item.id,
                        item.name, &item.value, item.status, &consumed);
        if (fields != 4 || hasTrailingCharacters(line, consumed) || item.id <= 0 ||
            !isfinite(item.value) || item.value < 0.0 || count == MAX_RECORDS ||
            !uniqueAssetId(loaded, count, item.id)) {
            malformed++;
            continue;
        }
        loaded[count++] = item;
    }
    if (ferror(file)) {
        perror(ASSETS_FILE);
        fclose(file);
        return 0;
    }
    fclose(file);
    memcpy(assets, loaded, count * sizeof loaded[0]);
    assetCount = count;
    printf("Loaded %zu asset record(s); skipped %zu malformed row(s).\n", count, malformed);
    return 1;
}

static int loadBudgetsText(void)
{
    Budget loaded[MAX_RECORDS];
    size_t count = 0;
    size_t malformed = 0;
    char line[512];
    FILE *file = fopen(BUDGETS_FILE, "r");

    if (file == NULL) {
        perror(BUDGETS_FILE);
        return 0;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        Budget item;
        int consumed = -1;
        int fields;
        if (!finishLine(file, line, sizeof line)) {
            malformed++;
            continue;
        }
        fields = sscanf(line, "%d|%47[^|]|%lf|%lf%n", &item.id,
                        item.department, &item.allocated, &item.spent, &consumed);
        if (fields != 4 || hasTrailingCharacters(line, consumed) || item.id <= 0 ||
            !isfinite(item.allocated) || !isfinite(item.spent) ||
            item.allocated < 0.0 || item.spent < 0.0 || count == MAX_RECORDS ||
            !uniqueBudgetId(loaded, count, item.id)) {
            malformed++;
            continue;
        }
        loaded[count++] = item;
    }
    if (ferror(file)) {
        perror(BUDGETS_FILE);
        fclose(file);
        return 0;
    }
    fclose(file);
    memcpy(budgets, loaded, count * sizeof loaded[0]);
    budgetCount = count;
    printf("Loaded %zu budget record(s); skipped %zu malformed row(s).\n", count, malformed);
    return 1;
}

int saveAllData(void)
{
    int success;

    if (!ensureDirectory("data")) {
        return 0;
    }
    success = saveEmployeesText() && saveSuppliersText() && saveAssetsText() && saveBudgetsText();
    puts(success ? "All text data saved." : "Some data could not be saved.");
    return success;
}

int loadAllData(void)
{
    int employeesLoaded = loadEmployeesText();
    int suppliersLoaded = loadSuppliersText();
    int assetsLoaded = loadAssetsText();
    int budgetsLoaded = loadBudgetsText();
    int success = employeesLoaded && suppliersLoaded && assetsLoaded && budgetsLoaded;

    puts(success ? "All available text data loaded." : "One or more data files could not be loaded.");
    return success;
}

int saveEmployeesBinary(void)
{
    FILE *file;

    if (!ensureDirectory("data")) {
        return 0;
    }
    file = fopen(EMPLOYEES_BINARY_FILE, "wb");
    if (file == NULL) {
        perror(EMPLOYEES_BINARY_FILE);
        return 0;
    }
    if (fwrite(employees, sizeof employees[0], employeeCount, file) != employeeCount) {
        perror(EMPLOYEES_BINARY_FILE);
        fclose(file);
        return 0;
    }
    if (fclose(file) != 0) {
        perror(EMPLOYEES_BINARY_FILE);
        return 0;
    }
    printf("Saved %zu employee record(s) in binary format.\n", employeeCount);
    return 1;
}

int loadEmployeesBinary(void)
{
    Employee loaded[MAX_RECORDS];
    FILE *file = fopen(EMPLOYEES_BINARY_FILE, "rb");
    long fileSize;
    size_t count;
    size_t index;

    if (file == NULL) {
        perror(EMPLOYEES_BINARY_FILE);
        return 0;
    }
    if (fseek(file, 0, SEEK_END) != 0 || (fileSize = ftell(file)) < 0 ||
        fseek(file, 0, SEEK_SET) != 0 ||
        fileSize % (long)sizeof loaded[0] != 0 ||
        (unsigned long)(fileSize / (long)sizeof loaded[0]) > MAX_RECORDS) {
        puts("Binary employee file has an invalid size.");
        fclose(file);
        return 0;
    }
    count = (size_t)(fileSize / (long)sizeof loaded[0]);
    if (fread(loaded, sizeof loaded[0], count, file) != count) {
        perror(EMPLOYEES_BINARY_FILE);
        fclose(file);
        return 0;
    }
    if (fclose(file) != 0) {
        perror(EMPLOYEES_BINARY_FILE);
        return 0;
    }
    for (index = 0; index < count; index++) {
        if (loaded[index].id <= 0 || !isfinite(loaded[index].salary) ||
            loaded[index].salary < 0.0 ||
            memchr(loaded[index].name, '\0', sizeof loaded[index].name) == NULL ||
            memchr(loaded[index].role, '\0', sizeof loaded[index].role) == NULL ||
            !uniqueEmployeeId(loaded, index, loaded[index].id)) {
            puts("Binary employee file contains an invalid record.");
            return 0;
        }
    }
    memcpy(employees, loaded, count * sizeof loaded[0]);
    employeeCount = count;
    printf("Loaded %zu employee record(s) from binary format.\n", count);
    return 1;
}

static int copyFile(const char *sourcePath, const char *destinationPath)
{
    FILE *source = fopen(sourcePath, "rb");
    FILE *destination;
    int character;
    int success = 1;

    if (source == NULL) {
        perror(sourcePath);
        return 0;
    }
    destination = fopen(destinationPath, "wb");
    if (destination == NULL) {
        perror(destinationPath);
        fclose(source);
        return 0;
    }
    while ((character = fgetc(source)) != EOF) {
        if (fputc(character, destination) == EOF) {
            success = 0;
            break;
        }
    }
    if (ferror(source)) {
        success = 0;
    }
    if (fclose(source) != 0) {
        success = 0;
    }
    if (fclose(destination) != 0) {
        success = 0;
    }
    if (!success) {
        perror("Backup copy");
    }
    return success;
}

int backupData(void)
{
    static const char *files[][2] = {
        {EMPLOYEES_FILE, "data/backup/employees.txt"},
        {SUPPLIERS_FILE, "data/backup/suppliers.txt"},
        {ASSETS_FILE, "data/backup/assets.txt"},
        {BUDGETS_FILE, "data/backup/budgets.txt"},
        {EMPLOYEES_BINARY_FILE, "data/backup/employees.bin"}
    };
    size_t index;
    size_t copied = 0;

    if (!ensureDirectory("data") || !ensureDirectory("data/backup")) {
        return 0;
    }
    for (index = 0; index < sizeof files / sizeof files[0]; index++) {
        if (copyFile(files[index][0], files[index][1])) {
            copied++;
        }
    }
    printf("Backed up %zu data file(s) to data/backup.\n", copied);
    return copied > 0;
}
