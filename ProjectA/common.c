#include "mfms.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Read one line, trim outer whitespace, and discard excess characters safely. */
static int read_line(const char *prompt, char *value, unsigned long size) {
    size_t length;
    int character;

    printf("%s", prompt);
    fflush(stdout);
    if (fgets(value, (int)size, stdin) == NULL) {
        return 0;
    }

    length = strlen(value);
    if (length > 0 && value[length - 1] == '\n') {
        value[--length] = '\0';
    } else {
        while ((character = getchar()) != '\n' && character != EOF) {
        }
    }

    while (length > 0 && isspace((unsigned char)value[length - 1])) {
        value[--length] = '\0';
    }
    {
        size_t first = 0;
        while (isspace((unsigned char)value[first])) {
            first++;
        }
        if (first > 0) {
            memmove(value, value + first, strlen(value + first) + 1);
        }
    }

    return 1;
}

int read_non_empty(const char *prompt, char *value, unsigned long size) {
    while (read_line(prompt, value, size)) {
        if (value[0] != '\0') {
            return 1;
        }
        printf("This field cannot be empty. Try again.\n");
    }
    return 0;
}

int read_int(const char *prompt, int *value) {
    char line[TEXT_LENGTH];

    while (read_line(prompt, line, sizeof(line))) {
        char *end;
        long parsed;

        errno = 0;
        parsed = strtol(line, &end, 10);
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (line[0] != '\0' && *end == '\0' && errno != ERANGE &&
            parsed >= INT_MIN && parsed <= INT_MAX) {
            *value = (int)parsed;
            return 1;
        }
        printf("Enter a whole number.\n");
    }
    return 0;
}

int read_float(const char *prompt, float *value) {
    char line[TEXT_LENGTH];

    while (read_line(prompt, line, sizeof(line))) {
        char *end;
        float parsed;

        errno = 0;
        parsed = strtof(line, &end);
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (line[0] != '\0' && *end == '\0' && errno != ERANGE &&
            parsed == parsed) {
            *value = parsed;
            return 1;
        }
        printf("Enter a valid number.\n");
    }
    return 0;
}