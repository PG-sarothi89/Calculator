#ifndef MATHEMATICAL_H
#define MATHEMATICAL_H

#define SMARTCALC_PI 3.14159265358979323846
#define TRIG_EPSILON 1e-12
#define MAX_ARITH_NUMBERS 100
#define MAX_GCD_LCM_NUMBERS 10

enum ArithmeticOp {
    ARITH_ADD = 1,
    ARITH_SUB = 2,
    ARITH_MUL = 3,
    ARITH_DIV = 4
};

enum TrigOperation {
    TRIG_SIN = 1,
    TRIG_COS = 2,
    TRIG_TAN = 3
};

enum LogType {
    LOG_NATURAL = 1,
    LOG_BASE10 = 2
};

void mathematicalMenu(void);

double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
int divide(double a, double b, double *result);
int calculateArithmeticSeries(int op, const double *numbers, int count,
                              double *result);
int modulusInt(long long a, long long b, long long *result);

int calculatePower(double base, double exponent, double *result);
int calculateSquareRoot(double value, double *result);

int calculatePercentage(double percent, double value, double *result);
int calculateWhatPercent(double part, double total, double *result);
int calculatePercentageChange(double oldValue, double newValue, double *result);

int calculateFactorial(unsigned int n, unsigned long long *result);
unsigned long long calculateGCD(unsigned long long a, unsigned long long b);
int calculateLCM(unsigned long long a, unsigned long long b,
                 unsigned long long *result);
unsigned long long calculateGCDMultiple(const unsigned long long *numbers,
                                        int count);
int calculateLCMMultiple(const unsigned long long *numbers, int count,
                         unsigned long long *result);
int isPrime(long long n);

double toRadians(double degrees);
int calculateTrigonometry(int operation, double angle, int isDegree,
                          double *result);

int calculateLogarithm(double value, int logType, double *result);
int calculateCustomLogarithm(double value, double base, double *result);

#endif /* MATHEMATICAL_H */
