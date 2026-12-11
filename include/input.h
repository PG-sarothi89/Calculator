#ifndef INPUT_H
#define INPUT_H

/*
 * Input validation helpers using fgets() + strtol()/strtod().
 * Prompt functions re-prompt on invalid input and return 1 on success,
 * or 0 if EOF is reached on stdin.
 */

int readInt(const char *prompt, int *value);
int readLongLong(const char *prompt, long long *value);
int readDouble(const char *prompt, double *value);
int readChoice(const char *prompt, int min, int max, int *choice);
int readConfirmation(const char *prompt);

#endif /* INPUT_H */
