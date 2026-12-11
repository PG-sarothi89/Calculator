#include "mathematical.h"
#include "history.h"
#include "input.h"
#include "utils.h"

#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static unsigned long long absToULL(long long n) {
    if (n >= 0) {
        return (unsigned long long)n;
    }
    return (unsigned long long)(-(n + 1)) + 1ULL;
}

double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

int divide(double a, double b, double *result) {
    if (result == NULL || b == 0.0) {
        return 0;
    }
    double res = a / b;
    if (!isfinite(res)) {
        return 0;
    }
    *result = res;
    return 1;
}

int calculateArithmeticSeries(int op, const double *numbers, int count,
                              double *result) {
    if (numbers == NULL || result == NULL || count < 2) {
        return 0;
    }

    double acc = numbers[0];
    if (!isfinite(acc)) {
        return 0;
    }

    for (int i = 1; i < count; i++) {
        switch (op) {
            case ARITH_ADD:
                acc = add(acc, numbers[i]);
                break;
            case ARITH_SUB:
                acc = subtract(acc, numbers[i]);
                break;
            case ARITH_MUL:
                acc = multiply(acc, numbers[i]);
                break;
            case ARITH_DIV:
                if (!divide(acc, numbers[i], &acc)) {
                    return 0;
                }
                break;
            default:
                return 0;
        }
        if (!isfinite(acc)) {
            return 0;
        }
    }

    *result = acc;
    return 1;
}

int modulusInt(long long a, long long b, long long *result) {
    if (result == NULL || b == 0) {
        return 0;
    }
    if (a == LLONG_MIN && b == -1) {
        return 0;
    }
    *result = a % b;
    return 1;
}

int calculatePower(double base, double exponent, double *result) {
    if (result == NULL) {
        return 0;
    }
    if (base == 0.0 && exponent < 0.0) {
        return 0;
    }
    if (base < 0.0 && floor(exponent) != exponent) {
        return 0;
    }

    errno = 0;
    double res = pow(base, exponent);
    if (errno == EDOM || errno == ERANGE || !isfinite(res)) {
        return 0;
    }

    *result = res;
    return 1;
}

int calculateSquareRoot(double value, double *result) {
    if (result == NULL || value < 0.0) {
        return 0;
    }
    double res = sqrt(value);
    if (!isfinite(res)) {
        return 0;
    }
    *result = res;
    return 1;
}

int calculatePercentage(double percent, double value, double *result) {
    if (result == NULL) {
        return 0;
    }
    double res = (percent / 100.0) * value;
    if (!isfinite(res)) {
        return 0;
    }
    *result = res;
    return 1;
}

int calculateWhatPercent(double part, double total, double *result) {
    if (result == NULL || total == 0.0) {
        return 0;
    }
    double res = (part / total) * 100.0;
    if (!isfinite(res)) {
        return 0;
    }
    *result = res;
    return 1;
}

int calculatePercentageChange(double oldValue, double newValue, double *result) {
    if (result == NULL || oldValue <= 0.0) {
        return 0;
    }
    double res = ((newValue - oldValue) / oldValue) * 100.0;
    if (!isfinite(res)) {
        return 0;
    }
    *result = res;
    return 1;
}

int calculateFactorial(unsigned int n, unsigned long long *result) {
    if (result == NULL || n > 20U) {
        return 0;
    }

    unsigned long long acc = 1ULL;
    for (unsigned int i = 2U; i <= n; i++) {
        if (acc > ULLONG_MAX / i) {
            return 0;
        }
        acc *= i;
    }
    *result = acc;
    return 1;
}

unsigned long long calculateGCD(unsigned long long a, unsigned long long b) {
    while (b != 0ULL) {
        unsigned long long remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

int calculateLCM(unsigned long long a, unsigned long long b,
                 unsigned long long *result) {
    if (result == NULL) {
        return 0;
    }
    if (a == 0ULL || b == 0ULL) {
        *result = 0ULL;
        return 1;
    }

    unsigned long long g = calculateGCD(a, b);
    unsigned long long reduced = a / g;
    if (reduced > ULLONG_MAX / b) {
        return 0;
    }

    *result = reduced * b;
    return 1;
}

unsigned long long calculateGCDMultiple(const unsigned long long *numbers,
                                        int count) {
    if (count <= 0 || numbers == NULL) {
        return 0ULL;
    }

    unsigned long long gcd = numbers[0];
    for (int i = 1; i < count; i++) {
        gcd = calculateGCD(gcd, numbers[i]);
    }
    return gcd;
}

int calculateLCMMultiple(const unsigned long long *numbers, int count,
                         unsigned long long *result) {
    if (result == NULL || count < 0 || (count > 0 && numbers == NULL)) {
        return 0;
    }
    if (count == 0) {
        *result = 0ULL;
        return 1;
    }

    for (int i = 0; i < count; i++) {
        if (numbers[i] == 0ULL) {
            *result = 0ULL;
            return 1;
        }
    }

    unsigned long long lcm = numbers[0];
    for (int i = 1; i < count; i++) {
        if (!calculateLCM(lcm, numbers[i], &lcm)) {
            return 0;
        }
    }

    *result = lcm;
    return 1;
}

int isPrime(long long n) {
    if (n <= 1) {
        return 0;
    }
    if (n == 2) {
        return 1;
    }
    if (n % 2 == 0) {
        return 0;
    }

    for (long long d = 3; d <= n / d; d += 2) {
        if (n % d == 0) {
            return 0;
        }
    }
    return 1;
}

double toRadians(double degrees) {
    return degrees * (SMARTCALC_PI / 180.0);
}

int calculateTrigonometry(int operation, double angle, int isDegree,
                          double *result) {
    if (result == NULL) {
        return 0;
    }

    double rad = isDegree ? toRadians(fmod(angle, 360.0)) : angle;
    double res = 0.0;

    switch (operation) {
        case TRIG_SIN:
            res = sin(rad);
            break;
        case TRIG_COS:
            res = cos(rad);
            break;
        case TRIG_TAN:
            if (fabs(cos(rad)) < TRIG_EPSILON) {
                return 0;
            }
            res = tan(rad);
            break;
        default:
            return 0;
    }

    if (!isfinite(res)) {
        return 0;
    }
    if (fabs(res) < TRIG_EPSILON) {
        res = 0.0;
    }
    *result = res;
    return 1;
}

int calculateLogarithm(double value, int logType, double *result) {
    if (result == NULL || value <= 0.0) {
        return 0;
    }

    double res = 0.0;
    switch (logType) {
        case LOG_NATURAL:
            res = log(value);
            break;
        case LOG_BASE10:
            res = log10(value);
            break;
        default:
            return 0;
    }

    if (!isfinite(res)) {
        return 0;
    }
    *result = res;
    return 1;
}

int calculateCustomLogarithm(double value, double base, double *result) {
    if (result == NULL || value <= 0.0 || base <= 0.0 ||
        fabs(base - 1.0) < TRIG_EPSILON) {
        return 0;
    }

    double denom = log(base);
    if (fabs(denom) < TRIG_EPSILON) {
        return 0;
    }

    double res = log(value) / denom;
    if (!isfinite(res)) {
        return 0;
    }
    *result = res;
    return 1;
}

static void buildArithmeticSummary(const double *numbers, int count,
                                   char symbol, char *buf, size_t size) {
    if (size == 0) {
        return;
    }
    buf[0] = '\0';
    size_t pos = 0;

    for (int i = 0; i < count; i++) {
        char numStr[64];
        char sep[8];
        formatDoubleTrimmed(numbers[i], numStr, sizeof(numStr));
        if (i == 0) {
            sep[0] = '\0';
        } else {
            snprintf(sep, sizeof(sep), " %c ", symbol);
        }

        size_t need = strlen(sep) + strlen(numStr);
        /* Reserve space for a clean truncation suffix if needed. */
        if (pos + need + 24 >= size) {
            snprintf(buf + pos, size - pos, " %c ... (%d numbers)", symbol, count);
            return;
        }

        int written = snprintf(buf + pos, size - pos, "%s%s", sep, numStr);
        if (written < 0) {
            return;
        }
        pos += (size_t)written;
    }
}

static void handleBasicArithmetic(void) {
    do {
        int op = 0;
        printf("\n--- Basic Arithmetic ---\n");
        printf("1. Addition (+) [n numbers]\n");
        printf("2. Subtraction (-) [n numbers]\n");
        printf("3. Multiplication (*) [n numbers]\n");
        printf("4. Division (/) [n numbers]\n");
        printf("5. Modulus (%% - integer operands only)\n");
        printf("0. Back\n");

        if (!readChoice("Select operation: ", 0, 5, &op) || op == 0) {
            return;
        }

        if (op == 5) {
            long long a = 0, b = 0, res = 0;
            if (!readLongLong("First integer: ", &a) ||
                !readLongLong("Second integer: ", &b)) {
                return;
            }
            if (!modulusInt(a, b, &res)) {
                printf("Error: Modulus by zero or integer overflow is not allowed.\n");
            } else {
                char aBuf[32], bBuf[32], inBuf[128], outBuf[64];
                formatLongLong(a, aBuf, sizeof(aBuf));
                formatLongLong(b, bBuf, sizeof(bBuf));
                snprintf(inBuf, sizeof(inBuf), "%s %% %s", aBuf, bBuf);
                formatLongLong(res, outBuf, sizeof(outBuf));
                printf("Result: %s = %s\n", inBuf, outBuf);
                saveHistory("Math", "Modulus", inBuf, outBuf);
            }
        } else {
            int count = 0;
            double numbers[MAX_ARITH_NUMBERS];
            double res = 0.0;
            int aborted = 0;

            if (!readChoice("How many numbers (2-100): ",
                            2, MAX_ARITH_NUMBERS, &count)) {
                return;
            }

            for (int i = 0; i < count; i++) {
                char prompt[32];
                snprintf(prompt, sizeof(prompt), "Number %d: ", i + 1);
                if (!readDouble(prompt, &numbers[i])) {
                    return;
                }
                if (op == ARITH_DIV && i > 0 && numbers[i] == 0.0) {
                    printf("Error: Division by zero is undefined.\n");
                    aborted = 1;
                    break;
                }
            }

            if (!aborted) {
                const char *opName = "";
                char symbol = '+';
                switch (op) {
                    case ARITH_ADD: opName = "Addition";       symbol = '+'; break;
                    case ARITH_SUB: opName = "Subtraction";    symbol = '-'; break;
                    case ARITH_MUL: opName = "Multiplication"; symbol = '*'; break;
                    case ARITH_DIV: opName = "Division";       symbol = '/'; break;
                }

                if (!calculateArithmeticSeries(op, numbers, count, &res)) {
                    printf("Error: Result is out of finite floating-point range.\n");
                } else {
                    char inBuf[256], resStr[64];
                    buildArithmeticSummary(numbers, count, symbol,
                                           inBuf, sizeof(inBuf));
                    formatDoubleTrimmed(res, resStr, sizeof(resStr));
                    printf("Result: %s = %s\n", inBuf, resStr);
                    saveHistory("Math", opName, inBuf, resStr);
                }
            }
        }
    } while (readConfirmation("\nPerform another basic arithmetic operation? (y/n): "));
}

static void handlePowerAndSqrt(void) {
    do {
        int op = 0;
        printf("\n--- Power and Square Root ---\n");
        printf("1. Power (base ^ exponent)\n");
        printf("2. Square Root (sqrt)\n");
        printf("0. Back\n");

        if (!readChoice("Select operation: ", 0, 2, &op) || op == 0) {
            return;
        }

        if (op == 1) {
            double base = 0.0, exp = 0.0, res = 0.0;
            if (!readDouble("Enter base: ", &base) ||
                !readDouble("Enter exponent: ", &exp)) {
                return;
            }
            if (!calculatePower(base, exp, &res)) {
                printf("Error: Invalid power domain (e.g., 0^negative, negative base with non-integer exponent) or overflow.\n");
            } else {
                char bStr[64], eStr[64], rStr[64], inBuf[160];
                formatDoubleTrimmed(base, bStr, sizeof(bStr));
                formatDoubleTrimmed(exp, eStr, sizeof(eStr));
                formatDoubleTrimmed(res, rStr, sizeof(rStr));
                snprintf(inBuf, sizeof(inBuf), "%s ^ %s", bStr, eStr);
                printf("Result: %s = %s\n", inBuf, rStr);
                saveHistory("Math", "Power", inBuf, rStr);
            }
        } else {
            double val = 0.0, res = 0.0;
            if (!readDouble("Enter non-negative number: ", &val)) {
                return;
            }
            if (!calculateSquareRoot(val, &res)) {
                printf("Error: Square root is not defined for negative real numbers.\n");
            } else {
                char vStr[64], rStr[64], inBuf[96];
                formatDoubleTrimmed(val, vStr, sizeof(vStr));
                formatDoubleTrimmed(res, rStr, sizeof(rStr));
                snprintf(inBuf, sizeof(inBuf), "sqrt(%s)", vStr);
                printf("Result: %s = %s\n", inBuf, rStr);
                saveHistory("Math", "Square Root", inBuf, rStr);
            }
        }
    } while (readConfirmation("\nPerform another power/square root calculation? (y/n): "));
}

static void handlePercentage(void) {
    do {
        int op = 0;
        printf("\n--- Percentage Calculator ---\n");
        printf("1. Find X%% of Y\n");
        printf("2. Find what percentage X is of Y\n");
        printf("3. Percentage increase / decrease (from old to new)\n");
        printf("0. Back\n");

        if (!readChoice("Select operation: ", 0, 3, &op) || op == 0) {
            return;
        }

        if (op == 1) {
            double x = 0.0, y = 0.0, res = 0.0;
            if (!readDouble("Enter percentage (X): ", &x) ||
                !readDouble("Enter value (Y): ", &y)) {
                return;
            }
            if (!calculatePercentage(x, y, &res)) {
                printf("Error: Calculation overflow.\n");
            } else {
                char xStr[64], yStr[64], rStr[64], inBuf[160];
                formatDoubleTrimmed(x, xStr, sizeof(xStr));
                formatDoubleTrimmed(y, yStr, sizeof(yStr));
                formatDoubleTrimmed(res, rStr, sizeof(rStr));
                snprintf(inBuf, sizeof(inBuf), "%s%% of %s", xStr, yStr);
                printf("Result: %s = %s\n", inBuf, rStr);
                saveHistory("Math", "Percentage of Value", inBuf, rStr);
            }
        } else if (op == 2) {
            double x = 0.0, y = 0.0, res = 0.0;
            if (!readDouble("Enter part (X): ", &x) ||
                !readDouble("Enter whole (Y, non-zero): ", &y)) {
                return;
            }
            if (!calculateWhatPercent(x, y, &res)) {
                printf("Error: Whole value (Y) cannot be zero or result overflowed.\n");
            } else {
                char xStr[64], yStr[64], rStr[64], inBuf[160], outBuf[80];
                formatDoubleTrimmed(x, xStr, sizeof(xStr));
                formatDoubleTrimmed(y, yStr, sizeof(yStr));
                formatDoubleTrimmed(res, rStr, sizeof(rStr));
                snprintf(inBuf, sizeof(inBuf), "%s of %s", xStr, yStr);
                snprintf(outBuf, sizeof(outBuf), "%s%%", rStr);
                printf("Result: %s is %s of %s\n", xStr, outBuf, yStr);
                saveHistory("Math", "Percentage Ratio", inBuf, outBuf);
            }
        } else {
            double oldVal = 0.0, newVal = 0.0, res = 0.0;
            if (!readDouble("Enter old value (> 0): ", &oldVal) ||
                !readDouble("Enter new value: ", &newVal)) {
                return;
            }
            if (!calculatePercentageChange(oldVal, newVal, &res)) {
                printf("Error: Old value must be greater than zero for percentage change.\n");
            } else {
                const char *trend = (res > 0.0) ? "increase"
                                  : (res < 0.0) ? "decrease"
                                                : "no change";
                char oStr[64], nStr[64], rStr[64], inBuf[160], outBuf[96];
                formatDoubleTrimmed(oldVal, oStr, sizeof(oStr));
                formatDoubleTrimmed(newVal, nStr, sizeof(nStr));
                formatDoubleTrimmed(fabs(res), rStr, sizeof(rStr));
                snprintf(inBuf, sizeof(inBuf), "%s to %s", oStr, nStr);
                if (fabs(res) < 1e-12) {
                    snprintf(outBuf, sizeof(outBuf), "0%% (no change)");
                } else {
                    snprintf(outBuf, sizeof(outBuf), "%s%% %s", rStr, trend);
                }
                printf("Result: %s\n", outBuf);
                saveHistory("Math", "Percentage Change", inBuf, outBuf);
            }
        }
    } while (readConfirmation("\nPerform another percentage calculation? (y/n): "));
}

static void handleFactorial(void) {
    do {
        long long n = 0;
        printf("\n--- Factorial (0! to 20!) ---\n");
        if (!readLongLong("Enter a non-negative integer (0-20): ", &n)) {
            return;
        }
        if (n < 0) {
            printf("Error: Factorial is not defined for negative integers.\n");
        } else if (n > 20) {
            char nBuf[32];
            formatLongLong(n, nBuf, sizeof(nBuf));
            printf("Error: %s! exceeds 64-bit unsigned integer range (maximum supported is 20!).\n",
                   nBuf);
        } else {
            unsigned long long res = 0;
            if (calculateFactorial((unsigned int)n, &res)) {
                char nBuf[32], inBuf[32], outBuf[32];
                formatLongLong(n, nBuf, sizeof(nBuf));
                snprintf(inBuf, sizeof(inBuf), "%s!", nBuf);
                formatULL(res, outBuf, sizeof(outBuf));
                printf("Result: %s = %s\n", inBuf, outBuf);
                saveHistory("Math", "Factorial", inBuf, outBuf);
            } else {
                printf("Error: Factorial overflow.\n");
            }
        }
    } while (readConfirmation("\nCalculate another factorial? (y/n): "));
}

static void buildIntTupleSummary(const long long *numbers, int count,
                                 char *buf, size_t size) {
    if (size == 0) {
        return;
    }
    size_t pos = 0;
    int openWritten = snprintf(buf, size, "(");
    if (openWritten < 0 || (size_t)openWritten >= size) {
        buf[0] = '\0';
        return;
    }
    pos = (size_t)openWritten;

    for (int i = 0; i < count; i++) {
        char numBuf[32];
        formatLongLong(numbers[i], numBuf, sizeof(numBuf));
        int written = snprintf(buf + pos, size - pos, "%s%s",
                               (i == 0) ? "" : ", ", numBuf);
        if (written < 0 || pos + (size_t)written >= size) {
            break;
        }
        pos += (size_t)written;
    }

    if (pos + 1 < size) {
        buf[pos++] = ')';
        buf[pos] = '\0';
    } else {
        buf[size - 1] = '\0';
    }
}

static void handleGcdLcm(void) {
    do {
        int count = 0;
        long long rawNumbers[MAX_GCD_LCM_NUMBERS];
        unsigned long long absNumbers[MAX_GCD_LCM_NUMBERS];

        printf("\n--- GCD and LCM (0 to %d numbers) ---\n", MAX_GCD_LCM_NUMBERS);
        printf("Note: GCD(0, 0) = 0; LCM with 0 is 0; for 0 numbers both are 0.\n");
        if (!readChoice("How many numbers (0-10): ",
                        0, MAX_GCD_LCM_NUMBERS, &count)) {
            return;
        }

        for (int i = 0; i < count; i++) {
            char prompt[32];
            snprintf(prompt, sizeof(prompt), "Number %d: ", i + 1);
            if (!readLongLong(prompt, &rawNumbers[i])) {
                return;
            }
            absNumbers[i] = absToULL(rawNumbers[i]);
        }

        unsigned long long gcd = calculateGCDMultiple(absNumbers, count);
        unsigned long long lcm = 0ULL;
        int lcmOk = calculateLCMMultiple(absNumbers, count, &lcm);

        char inBuf[256];
        buildIntTupleSummary(rawNumbers, count, inBuf, sizeof(inBuf));

        char gcdBuf[32];
        formatULL(gcd, gcdBuf, sizeof(gcdBuf));
        printf("Result: GCD%s = %s\n", inBuf, gcdBuf);
        if (lcmOk) {
            char lcmBuf[32], outBuf[128];
            formatULL(lcm, lcmBuf, sizeof(lcmBuf));
            printf("Result: LCM%s = %s\n", inBuf, lcmBuf);
            snprintf(outBuf, sizeof(outBuf), "GCD = %s, LCM = %s", gcdBuf, lcmBuf);
            saveHistory("Math", "GCD & LCM", inBuf, outBuf);
        } else {
            char outBuf[64];
            printf("Warning: LCM%s overflows 64-bit unsigned range.\n", inBuf);
            snprintf(outBuf, sizeof(outBuf), "GCD = %s (LCM overflow)", gcdBuf);
            saveHistory("Math", "GCD", inBuf, outBuf);
        }
    } while (readConfirmation("\nCalculate GCD/LCM for another set of numbers? (y/n): "));
}

static void handlePrimeChecker(void) {
    do {
        long long n = 0;
        printf("\n--- Prime Number Checker ---\n");
        if (!readLongLong("Enter an integer: ", &n)) {
            return;
        }

        int prime = isPrime(n);
        const char *label = prime ? "Prime" : "Not prime";
        char inBuf[32];
        formatLongLong(n, inBuf, sizeof(inBuf));
        printf("Result: %s is %s.\n", inBuf, label);
        saveHistory("Math", "Prime Check", inBuf, label);
    } while (readConfirmation("\nCheck another number? (y/n): "));
}

static void handleTrigonometry(void) {
    do {
        int op = 0, mode = 0;
        double angle = 0.0, res = 0.0;

        printf("\n--- Trigonometry ---\n");
        printf("1. Sine (sin)\n");
        printf("2. Cosine (cos)\n");
        printf("3. Tangent (tan)\n");
        printf("0. Back\n");

        if (!readChoice("Select function: ", 0, 3, &op) || op == 0) {
            return;
        }

        printf("Angle mode: 1. Degrees   2. Radians\n");
        if (!readChoice("Select angle mode: ", 1, 2, &mode)) {
            return;
        }
        int isDegree = (mode == 1);

        if (!readDouble(isDegree ? "Enter angle (degrees): "
                                 : "Enter angle (radians): ", &angle)) {
            return;
        }

        if (!calculateTrigonometry(op, angle, isDegree, &res)) {
            printf("Error: Tangent is undefined / numerically unstable near 90 deg + 180k deg (tolerance %.0e).\n",
                   TRIG_EPSILON);
        } else {
            const char *fnName = (op == TRIG_SIN) ? "sin"
                               : (op == TRIG_COS) ? "cos" : "tan";
            const char *unit = isDegree ? "deg" : "rad";
            char aStr[64], rStr[64], inBuf[128];
            formatDoubleTrimmed(angle, aStr, sizeof(aStr));
            formatDoubleTrimmed(res, rStr, sizeof(rStr));
            snprintf(inBuf, sizeof(inBuf), "%s(%s %s)", fnName, aStr, unit);
            printf("Result: %s = %s\n", inBuf, rStr);
            saveHistory("Math", "Trigonometry", inBuf, rStr);
        }
    } while (readConfirmation("\nPerform another trigonometry calculation? (y/n): "));
}

static void handleLogarithm(void) {
    do {
        int op = 0;
        double value = 0.0, res = 0.0;

        printf("\n--- Logarithm ---\n");
        printf("1. Natural logarithm ln(x)\n");
        printf("2. Base-10 logarithm log10(x)\n");
        printf("3. Custom base logarithm log_b(x)\n");
        printf("0. Back\n");

        if (!readChoice("Select operation: ", 0, 3, &op) || op == 0) {
            return;
        }

        if (!readDouble("Enter x (x > 0): ", &value)) {
            return;
        }

        if (op == 1 || op == 2) {
            int logType = (op == 1) ? LOG_NATURAL : LOG_BASE10;
            if (!calculateLogarithm(value, logType, &res)) {
                printf("Error: Logarithm input x must be strictly greater than zero.\n");
            } else {
                const char *fn = (op == 1) ? "ln" : "log10";
                char vStr[64], rStr[64], inBuf[96];
                formatDoubleTrimmed(value, vStr, sizeof(vStr));
                formatDoubleTrimmed(res, rStr, sizeof(rStr));
                snprintf(inBuf, sizeof(inBuf), "%s(%s)", fn, vStr);
                printf("Result: %s = %s\n", inBuf, rStr);
                saveHistory("Math", "Logarithm", inBuf, rStr);
            }
        } else {
            double base = 0.0;
            if (!readDouble("Enter base b (b > 0, b != 1): ", &base)) {
                return;
            }
            if (!calculateCustomLogarithm(value, base, &res)) {
                printf("Error: x must be > 0, and base must be > 0 and != 1.\n");
            } else {
                char vStr[64], bStr[64], rStr[64], inBuf[160];
                formatDoubleTrimmed(value, vStr, sizeof(vStr));
                formatDoubleTrimmed(base, bStr, sizeof(bStr));
                formatDoubleTrimmed(res, rStr, sizeof(rStr));
                snprintf(inBuf, sizeof(inBuf), "log_%s(%s)", bStr, vStr);
                printf("Result: %s = %s\n", inBuf, rStr);
                saveHistory("Math", "Custom Logarithm", inBuf, rStr);
            }
        }
    } while (readConfirmation("\nPerform another logarithm calculation? (y/n): "));
}

void mathematicalMenu(void) {
    int choice = -1;

    do {
        printf("\n========== MATHEMATICAL CALCULATOR ==========\n");
        printf("1. Basic Arithmetic\n");
        printf("2. Power and Square Root\n");
        printf("3. Percentage\n");
        printf("4. Factorial\n");
        printf("5. GCD and LCM\n");
        printf("6. Prime Number Checker\n");
        printf("7. Trigonometry\n");
        printf("8. Logarithm\n");
        printf("0. Back to Main Menu\n");
        printf("=============================================\n");

        if (!readChoice("Enter your choice: ", 0, 8, &choice)) {
            return;
        }

        switch (choice) {
            case 1: handleBasicArithmetic(); break;
            case 2: handlePowerAndSqrt(); break;
            case 3: handlePercentage(); break;
            case 4: handleFactorial(); break;
            case 5: handleGcdLcm(); break;
            case 6: handlePrimeChecker(); break;
            case 7: handleTrigonometry(); break;
            case 8: handleLogarithm(); break;
            case 0: break;
        }
    } while (choice != 0);
}
