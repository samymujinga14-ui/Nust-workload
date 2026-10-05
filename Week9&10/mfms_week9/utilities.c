#include "utilities.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void discardLine(void)
{
    int character;
    while ((character = getchar()) != '\n' && character != EOF) {
    }
}

int readInt(const char *prompt, int minimum, int maximum)
{
    char input[128];
    char *end;
    long value;

    for (;;) {
        printf("%s", prompt);
        if (fgets(input, sizeof input, stdin) == NULL) {
            return minimum;
        }
        if (strchr(input, '\n') == NULL && !feof(stdin)) {
            discardLine();
            puts("Input is too long. Try again.");
            continue;
        }
        errno = 0;
        value = strtol(input, &end, 10);
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (errno == 0 && end != input && *end == '\0' &&
            value >= minimum && value <= maximum) {
            return (int)value;
        }
        printf("Enter a whole number from %d to %d.\n", minimum, maximum);
    }
}

double readDouble(const char *prompt, double minimum)
{
    char input[128];
    char *end;
    double value;

    for (;;) {
        printf("%s", prompt);
        if (fgets(input, sizeof input, stdin) == NULL) {
            return minimum;
        }
        if (strchr(input, '\n') == NULL && !feof(stdin)) {
            discardLine();
            puts("Input is too long. Try again.");
            continue;
        }
        errno = 0;
        value = strtod(input, &end);
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (errno == 0 && end != input && *end == '\0' && isfinite(value) &&
            value >= minimum) {
            return value;
        }
        printf("Enter a finite number no smaller than %.2f.\n", minimum);
    }
}

void readLine(const char *prompt, char *buffer, size_t bufferSize)
{
    size_t length;
    size_t index;

    if (bufferSize == 0) {
        return;
    }
    for (;;) {
        printf("%s", prompt);
        if (fgets(buffer, (int)bufferSize, stdin) == NULL) {
            buffer[0] = '\0';
            return;
        }
        length = strlen(buffer);
        if (length > 0 && buffer[length - 1] == '\n') {
            buffer[--length] = '\0';
        } else if (!feof(stdin)) {
            discardLine();
            puts("Input is too long. Try again.");
            continue;
        }
        for (index = 0; index < length; index++) {
            if (buffer[index] == '|' || buffer[index] == '\t') {
                buffer[index] = '/';
            }
        }
        if (length > 0) {
            return;
        }
        puts("This field cannot be empty.");
    }
}

void pauseScreen(void)
{
    char input[8];
    printf("\nPress Enter to continue...");
    (void)fgets(input, sizeof input, stdin);
}
