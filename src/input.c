#include "input.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_BUFFER_SIZE 256

/*
 * Reads one line from stdin into buf.
 * Returns 1 on success, 0 on EOF, -1 if the line exceeded buf size (drained).
 */
static int readLine(const char *prompt, char *buf, size_t size) {
    if (prompt != NULL) {
        printf("%s", prompt);
        fflush(stdout);
    }

    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
        return 1;
    }

    /* If EOF happened right after characters without newline, accept the line. */
    if (feof(stdin)) {
        return 1;
    }

    /* Line exceeded buffer size: drain remaining characters until newline/EOF. */
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
    return -1;
}

static int isWhitespaceOnly(const char *s) {
    while (*s != '\0') {
        if (!isspace((unsigned char)*s)) {
            return 0;
        }
        s++;
    }
    return 1;
}

int readLongLong(const char *prompt, long long *value) {
    char buf[INPUT_BUFFER_SIZE];
    if (value == NULL) {
        return 0;
    }

    for (;;) {
        int status = readLine(prompt, buf, sizeof(buf));
        if (status == 0) {
            return 0;
        }
        if (status < 0) {
            printf("Error: Input line is too long. Please try again.\n");
            continue;
        }
        if (isWhitespaceOnly(buf)) {
            printf("Error: Input cannot be empty. Please enter a whole number.\n");
            continue;
        }

        errno = 0;
        char *endptr = NULL;
        long long parsed = strtoll(buf, &endptr, 10);

        if (endptr == buf || !isWhitespaceOnly(endptr)) {
            printf("Error: Invalid whole number. Please enter digits only.\n");
            continue;
        }
        if (errno == ERANGE) {
            printf("Error: Number is out of supported integer range.\n");
            continue;
        }

        *value = parsed;
        return 1;
    }
}

int readInt(const char *prompt, int *value) {
    if (value == NULL) {
        return 0;
    }

    for (;;) {
        long long temp = 0;
        if (!readLongLong(prompt, &temp)) {
            return 0;
        }
        if (temp < INT_MIN || temp > INT_MAX) {
            printf("Error: Integer must be between %d and %d.\n", INT_MIN, INT_MAX);
            continue;
        }
        *value = (int)temp;
        return 1;
    }
}

int readDouble(const char *prompt, double *value) {
    char buf[INPUT_BUFFER_SIZE];
    if (value == NULL) {
        return 0;
    }

    for (;;) {
        int status = readLine(prompt, buf, sizeof(buf));
        if (status == 0) {
            return 0;
        }
        if (status < 0) {
            printf("Error: Input line is too long. Please try again.\n");
            continue;
        }
        if (isWhitespaceOnly(buf)) {
            printf("Error: Input cannot be empty. Please enter a number.\n");
            continue;
        }

        errno = 0;
        char *endptr = NULL;
        double parsed = strtod(buf, &endptr);

        if (endptr == buf || !isWhitespaceOnly(endptr)) {
            printf("Error: Invalid numeric input. Please enter a valid number.\n");
            continue;
        }
        if (errno == ERANGE || !isfinite(parsed)) {
            printf("Error: Number is out of range or not finite.\n");
            continue;
        }

        *value = parsed;
        return 1;
    }
}

int readChoice(const char *prompt, int min, int max, int *choice) {
    if (choice == NULL) {
        return 0;
    }

    for (;;) {
        int val = 0;
        if (!readInt(prompt, &val)) {
            return 0;
        }
        if (val < min || val > max) {
            printf("Error: Invalid choice. Please enter a number from %d to %d.\n",
                   min, max);
            continue;
        }
        *choice = val;
        return 1;
    }
}

int readConfirmation(const char *prompt) {
    char buf[INPUT_BUFFER_SIZE];

    for (;;) {
        int status = readLine(prompt, buf, sizeof(buf));
        if (status == 0) {
            return 0;
        }
        if (status < 0) {
            printf("Error: Input line is too long. Please enter 'y' or 'n'.\n");
            continue;
        }

        const char *p = buf;
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }

        char word[16];
        size_t idx = 0;
        while (p[idx] != '\0' && !isspace((unsigned char)p[idx]) &&
               idx < sizeof(word) - 1) {
            word[idx] = (char)tolower((unsigned char)p[idx]);
            idx++;
        }
        word[idx] = '\0';

        if (idx > 0 && isWhitespaceOnly(p + idx)) {
            if (strcmp(word, "y") == 0 || strcmp(word, "yes") == 0) {
                return 1;
            }
            if (strcmp(word, "n") == 0 || strcmp(word, "no") == 0) {
                return 0;
            }
        }

        printf("Error: Please enter 'y' (yes) or 'n' (no).\n");
    }
}
