#ifndef RECORDS_H
#define RECORDS_H

#include <stddef.h>

#define MAX_RECORDS 100

typedef struct {
    int id;
    char name[64];
    char role[48];
    double salary;
} Employee;

typedef struct {
    int id;
    char name[64];
    char contact[64];
    char phone[32];
} Supplier;

typedef struct {
    int id;
    char name[64];
    double value;
    char status[32];
} Asset;

typedef struct {
    int id;
    char department[48];
    double allocated;
    double spent;
} Budget;

extern Employee employees[MAX_RECORDS];
extern size_t employeeCount;
extern Supplier suppliers[MAX_RECORDS];
extern size_t supplierCount;
extern Asset assets[MAX_RECORDS];
extern size_t assetCount;
extern Budget budgets[MAX_RECORDS];
extern size_t budgetCount;

#endif
