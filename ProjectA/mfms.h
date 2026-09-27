#ifndef MFMS_H
#define MFMS_H

#define MAX_RECORDS 100
#define TEXT_LENGTH 100

/* Shared record layouts let reports read the data owned by each module. */
typedef struct {
    int id;
    char name[TEXT_LENGTH];
    char position[TEXT_LENGTH];
    float salary;
} Employee;

typedef struct {
    int id;
    char name[TEXT_LENGTH];
    char contact[TEXT_LENGTH];
    char goods_supplied[TEXT_LENGTH];
} Supplier;

typedef struct {
    int id;
    char name[TEXT_LENGTH];
    char condition[TEXT_LENGTH];
    float value;
    char assigned_to[TEXT_LENGTH];
} Asset;

typedef struct {
    int id;
    char department[TEXT_LENGTH];
    float allocated_amount;
    float spent_amount;
} Budget;

/* Input helpers return 0 when the user sends end-of-file (for example Ctrl+Z). */
int read_non_empty(const char *prompt, char *value, unsigned long size);
int read_int(const char *prompt, int *value);
int read_float(const char *prompt, float *value);

extern Employee employees[MAX_RECORDS];
extern int employee_count;
extern Supplier suppliers[MAX_RECORDS];
extern int supplier_count;
extern Asset assets[MAX_RECORDS];
extern int asset_count;
extern Budget budgets[MAX_RECORDS];
extern int budget_count;

void employee_menu(void);
void supplier_menu(void);
void asset_menu(void);
void budget_menu(void);
void reports_menu(void);

#endif