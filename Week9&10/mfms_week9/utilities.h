#ifndef UTILITIES_H
#define UTILITIES_H

#include <stddef.h>

typedef struct {
    int id;
    char name[64];
    char role[48];
    double salary;
} EmployeeInput;

int readInt(const char *prompt, int minimum, int maximum);
double readDouble(const char *prompt, double minimum);
void readLine(const char *prompt, char *buffer, size_t bufferSize);
void pauseScreen(void);

#endif
