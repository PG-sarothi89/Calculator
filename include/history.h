#ifndef HISTORY_H
#define HISTORY_H

#ifndef HISTORY_FILE
#ifdef USE_TEST_HISTORY
#define HISTORY_FILE "data/test_history.txt"
#else
#define HISTORY_FILE "data/history.txt"
#endif
#endif

void historyMenu(void);
int saveHistory(const char *category, const char *operation,
                const char *inputSummary, const char *resultSummary);
void viewHistory(void);
int clearHistory(void);

#endif /* HISTORY_H */
