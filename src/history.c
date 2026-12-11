#include "history.h"
#include "input.h"

#include <stdio.h>
#include <string.h>

#define HISTORY_LINE_SIZE 1024

int saveHistory(const char *category, const char *operation,
                const char *inputSummary, const char *resultSummary) {
    if (category == NULL || operation == NULL ||
        inputSummary == NULL || resultSummary == NULL) {
        return 0;
    }

    FILE *fp = fopen(HISTORY_FILE, "a");
    if (fp == NULL) {
        printf("Warning: Unable to open history file '%s' for writing.\n",
               HISTORY_FILE);
        return 0;
    }

    int written = fprintf(fp, "[%s] %s | %s | Result: %s\n",
                          category, operation, inputSummary, resultSummary);
    int closeStatus = fclose(fp);

    if (written < 0 || closeStatus != 0) {
        printf("Warning: Failed to write calculation history.\n");
        return 0;
    }
    return 1;
}

void viewHistory(void) {
    FILE *fp = fopen(HISTORY_FILE, "r");
    if (fp == NULL) {
        printf("\nNo history found.\n");
        return;
    }

    char line[HISTORY_LINE_SIZE];
    int count = 0;

    printf("\n============== CALCULATION HISTORY ==============\n");
    while (fgets(line, sizeof(line), fp) != NULL) {
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        if (line[0] == '\0') {
            continue;
        }
        count++;
        printf("%d. %s\n", count, line);
    }

    if (ferror(fp)) {
        printf("Error: Failed while reading history file.\n");
    } else if (count == 0) {
        printf("No history found (history is empty).\n");
    }
    printf("=================================================\n");

    fclose(fp);
}

int clearHistory(void) {
    FILE *fp = fopen(HISTORY_FILE, "w");
    if (fp == NULL) {
        printf("Error: Unable to clear history file '%s'.\n", HISTORY_FILE);
        return 0;
    }
    if (fclose(fp) != 0) {
        printf("Error: Failed to close history file after clearing.\n");
        return 0;
    }
    return 1;
}

void historyMenu(void) {
    int choice = -1;

    do {
        printf("\n============== CALCULATION HISTORY ==============\n");
        printf("1. View History\n");
        printf("2. Clear History\n");
        printf("0. Back to Main Menu\n");
        printf("-------------------------------------------------\n");

        if (!readChoice("Enter your choice: ", 0, 2, &choice)) {
            return;
        }

        switch (choice) {
            case 1:
                viewHistory();
                break;
            case 2:
                if (readConfirmation("Are you sure you want to clear all history? (y/n): ")) {
                    if (clearHistory()) {
                        printf("History cleared successfully.\n");
                    }
                } else {
                    printf("Clear history cancelled.\n");
                }
                break;
            case 0:
                break;
        }
    } while (choice != 0);
}
