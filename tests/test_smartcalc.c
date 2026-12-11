#include "converter.h"
#include "health.h"
#include "history.h"
#include "mathematical.h"

#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static int testsRun = 0;
static int testsFailed = 0;

#define ASSERT_TRUE(cond) do { \
    testsRun++; \
    if (!(cond)) { \
        testsFailed++; \
        printf("FAIL [%s:%d]: %s\n", __FILE__, __LINE__, #cond); \
    } \
} while (0)

#define ASSERT_NEAR(actual, expected, tol) do { \
    testsRun++; \
    double _a = (actual); \
    double _e = (expected); \
    if (!isfinite(_a) || fabs(_a - _e) > (tol)) { \
        testsFailed++; \
        printf("FAIL [%s:%d]: %s = %.10g (expected %.10g)\n", \
               __FILE__, __LINE__, #actual, _a, _e); \
    } \
} while (0)

static void testMathModule(void) {
    double r = 0.0;
    long long ir = 0;
    unsigned long long ur = 0;

    ASSERT_NEAR(add(20.0, 30.0), 50.0, 1e-9);
    ASSERT_NEAR(subtract(20.0, 30.0), -10.0, 1e-9);
    ASSERT_NEAR(multiply(4.0, 5.0), 20.0, 1e-9);
    ASSERT_TRUE(divide(10.0, 4.0, &r) == 1);
    ASSERT_NEAR(r, 2.5, 1e-9);
    ASSERT_TRUE(divide(10.0, 0.0, &r) == 0);

    double addArr[] = {10.0, 20.0, 30.0, 40.0};
    double subArr[] = {100.0, 25.0, 15.0, 10.0};
    double mulArr[] = {2.0, 3.0, 4.0, 5.0};
    double divArr[] = {120.0, 3.0, 2.0, 5.0};
    double divZeroArr[] = {100.0, 5.0, 0.0, 2.0};
    ASSERT_TRUE(calculateArithmeticSeries(ARITH_ADD, addArr, 4, &r) == 1);
    ASSERT_NEAR(r, 100.0, 1e-9);
    ASSERT_TRUE(calculateArithmeticSeries(ARITH_SUB, subArr, 4, &r) == 1);
    ASSERT_NEAR(r, 50.0, 1e-9);
    ASSERT_TRUE(calculateArithmeticSeries(ARITH_MUL, mulArr, 4, &r) == 1);
    ASSERT_NEAR(r, 120.0, 1e-9);
    ASSERT_TRUE(calculateArithmeticSeries(ARITH_DIV, divArr, 4, &r) == 1);
    ASSERT_NEAR(r, 4.0, 1e-9);
    ASSERT_TRUE(calculateArithmeticSeries(ARITH_DIV, divZeroArr, 4, &r) == 0);
    ASSERT_TRUE(calculateArithmeticSeries(ARITH_ADD, addArr, 1, &r) == 0);

    ASSERT_TRUE(modulusInt(17, 5, &ir) == 1 && ir == 2);
    ASSERT_TRUE(modulusInt(17, 0, &ir) == 0);
    ASSERT_TRUE(modulusInt(LLONG_MIN, -1, &ir) == 0);

    ASSERT_TRUE(calculatePower(2.0, 5.0, &r) == 1);
    ASSERT_NEAR(r, 32.0, 1e-9);
    ASSERT_TRUE(calculatePower(3.0, 0.0, &r) == 1);
    ASSERT_NEAR(r, 1.0, 1e-9);
    ASSERT_TRUE(calculatePower(-2.0, 3.0, &r) == 1);
    ASSERT_NEAR(r, -8.0, 1e-9);
    ASSERT_TRUE(calculatePower(0.0, -2.0, &r) == 0);
    ASSERT_TRUE(calculatePower(-4.0, 0.5, &r) == 0);
    ASSERT_TRUE(calculatePower(2.0, 5000.0, &r) == 0);

    ASSERT_TRUE(calculateSquareRoot(144.0, &r) == 1);
    ASSERT_NEAR(r, 12.0, 1e-9);
    ASSERT_TRUE(calculateSquareRoot(0.0, &r) == 1);
    ASSERT_NEAR(r, 0.0, 1e-9);
    ASSERT_TRUE(calculateSquareRoot(-9.0, &r) == 0);

    ASSERT_TRUE(calculatePercentage(20.0, 500.0, &r) == 1);
    ASSERT_NEAR(r, 100.0, 1e-9);
    ASSERT_TRUE(calculateWhatPercent(25.0, 200.0, &r) == 1);
    ASSERT_NEAR(r, 12.5, 1e-9);
    ASSERT_TRUE(calculateWhatPercent(25.0, 0.0, &r) == 0);
    ASSERT_TRUE(calculatePercentageChange(80.0, 100.0, &r) == 1);
    ASSERT_NEAR(r, 25.0, 1e-9);
    ASSERT_TRUE(calculatePercentageChange(100.0, 75.0, &r) == 1);
    ASSERT_NEAR(r, -25.0, 1e-9);
    ASSERT_TRUE(calculatePercentageChange(0.0, 100.0, &r) == 0);
    ASSERT_TRUE(calculatePercentageChange(-10.0, 20.0, &r) == 0);

    ASSERT_TRUE(calculateFactorial(0, &ur) == 1 && ur == 1ULL);
    ASSERT_TRUE(calculateFactorial(1, &ur) == 1 && ur == 1ULL);
    ASSERT_TRUE(calculateFactorial(5, &ur) == 1 && ur == 120ULL);
    ASSERT_TRUE(calculateFactorial(20, &ur) == 1 && ur == 2432902008176640000ULL);
    ASSERT_TRUE(calculateFactorial(21, &ur) == 0);

    ASSERT_TRUE(calculateGCD(12ULL, 18ULL) == 6ULL);
    ASSERT_TRUE(calculateGCD(7ULL, 13ULL) == 1ULL);
    ASSERT_TRUE(calculateGCD(0ULL, 0ULL) == 0ULL);

    ASSERT_TRUE(calculateLCM(12ULL, 18ULL, &ur) == 1 && ur == 36ULL);
    ASSERT_TRUE(calculateLCM(7ULL, 13ULL, &ur) == 1 && ur == 91ULL);
    ASSERT_TRUE(calculateLCM(0ULL, 8ULL, &ur) == 1 && ur == 0ULL);
    ASSERT_TRUE(calculateLCM(ULLONG_MAX, ULLONG_MAX - 1ULL, &ur) == 0);

    /* Multi-number GCD & LCM (0 to 10 numbers) */
    ASSERT_TRUE(calculateGCDMultiple(NULL, 0) == 0ULL);
    ASSERT_TRUE(calculateLCMMultiple(NULL, 0, &ur) == 1 && ur == 0ULL);

    unsigned long long singleArr[] = {42ULL};
    ASSERT_TRUE(calculateGCDMultiple(singleArr, 1) == 42ULL);
    ASSERT_TRUE(calculateLCMMultiple(singleArr, 1, &ur) == 1 && ur == 42ULL);

    unsigned long long multiArr[] = {12ULL, 18ULL, 24ULL, 30ULL};
    ASSERT_TRUE(calculateGCDMultiple(multiArr, 4) == 6ULL);
    ASSERT_TRUE(calculateLCMMultiple(multiArr, 4, &ur) == 1 && ur == 360ULL);

    unsigned long long tenArr[10] = {6ULL, 12ULL, 18ULL, 24ULL, 30ULL,
                                     36ULL, 42ULL, 48ULL, 54ULL, 60ULL};
    ASSERT_TRUE(calculateGCDMultiple(tenArr, 10) == 6ULL);
    ASSERT_TRUE(calculateLCMMultiple(tenArr, 10, &ur) == 1 && ur == 15120ULL);

    unsigned long long zeroInArr[] = {ULLONG_MAX, ULLONG_MAX - 1ULL, 0ULL};
    ASSERT_TRUE(calculateGCDMultiple(zeroInArr, 3) == 1ULL);
    ASSERT_TRUE(calculateLCMMultiple(zeroInArr, 3, &ur) == 1 && ur == 0ULL);

    unsigned long long overflowArr[] = {ULLONG_MAX, ULLONG_MAX - 1ULL};
    ASSERT_TRUE(calculateLCMMultiple(overflowArr, 2, &ur) == 0);
    ASSERT_TRUE(calculateLCMMultiple(NULL, 2, &ur) == 0);
    ASSERT_TRUE(calculateLCMMultiple(multiArr, -1, &ur) == 0);

    ASSERT_TRUE(isPrime(2) == 1);
    ASSERT_TRUE(isPrime(17) == 1);
    ASSERT_TRUE(isPrime(1) == 0);
    ASSERT_TRUE(isPrime(0) == 0);
    ASSERT_TRUE(isPrime(21) == 0);
    ASSERT_TRUE(isPrime(-7) == 0);

    ASSERT_TRUE(calculateTrigonometry(TRIG_SIN, 30.0, 1, &r) == 1);
    ASSERT_NEAR(r, 0.5, 1e-9);
    ASSERT_TRUE(calculateTrigonometry(TRIG_COS, 60.0, 1, &r) == 1);
    ASSERT_NEAR(r, 0.5, 1e-9);
    ASSERT_TRUE(calculateTrigonometry(TRIG_TAN, 45.0, 1, &r) == 1);
    ASSERT_NEAR(r, 1.0, 1e-9);
    ASSERT_TRUE(calculateTrigonometry(TRIG_SIN, 0.0, 1, &r) == 1);
    ASSERT_NEAR(r, 0.0, 1e-9);
    ASSERT_TRUE(calculateTrigonometry(TRIG_TAN, 90.0, 1, &r) == 0);
    ASSERT_TRUE(calculateTrigonometry(TRIG_SIN, SMARTCALC_PI / 2.0, 0, &r) == 1);
    ASSERT_NEAR(r, 1.0, 1e-9);

    ASSERT_TRUE(calculateLogarithm(100.0, LOG_BASE10, &r) == 1);
    ASSERT_NEAR(r, 2.0, 1e-9);
    ASSERT_TRUE(calculateLogarithm(1.0, LOG_NATURAL, &r) == 1);
    ASSERT_NEAR(r, 0.0, 1e-9);
    ASSERT_TRUE(calculateLogarithm(0.0, LOG_BASE10, &r) == 0);
    ASSERT_TRUE(calculateLogarithm(-5.0, LOG_BASE10, &r) == 0);
    ASSERT_TRUE(calculateCustomLogarithm(8.0, 2.0, &r) == 1);
    ASSERT_NEAR(r, 3.0, 1e-9);
    ASSERT_TRUE(calculateCustomLogarithm(8.0, 1.0, &r) == 0);
}

static void testHealthModule(void) {
    double r = 0.0, lo = 0.0, hi = 0.0;

    ASSERT_TRUE(calculateBMI(70.0, 175.0, &r) == 1);
    ASSERT_NEAR(r, 22.85714286, 1e-6);
    ASSERT_TRUE(strcmp(getBMICategory(18.0), "Underweight range") == 0);
    ASSERT_TRUE(strcmp(getBMICategory(22.86), "Healthy / normal range") == 0);
    ASSERT_TRUE(strcmp(getBMICategory(27.0), "Overweight range") == 0);
    ASSERT_TRUE(strcmp(getBMICategory(31.0), "Obesity range") == 0);
    ASSERT_TRUE(calculateBMI(0.0, 175.0, &r) == 0);
    ASSERT_TRUE(calculateBMI(70.0, -175.0, &r) == 0);

    struct HealthInput male = {20, 70.0, 175.0, 'M'};
    ASSERT_TRUE(calculateBMR(&male, &r) == 1);
    ASSERT_NEAR(r, 1698.75, 1e-6);

    struct HealthInput female = {25, 60.0, 165.0, 'F'};
    ASSERT_TRUE(calculateBMR(&female, &r) == 1);
    ASSERT_NEAR(r, 1345.25, 1e-6);

    struct HealthInput badSex = {25, 60.0, 165.0, 'X'};
    ASSERT_TRUE(calculateBMR(&badSex, &r) == 0);

    ASSERT_NEAR(getActivityFactor(1), 1.200, 1e-9);
    ASSERT_NEAR(getActivityFactor(2), 1.375, 1e-9);
    ASSERT_NEAR(getActivityFactor(3), 1.550, 1e-9);
    ASSERT_NEAR(getActivityFactor(4), 1.725, 1e-9);
    ASSERT_NEAR(getActivityFactor(5), 1.900, 1e-9);
    ASSERT_NEAR(getActivityFactor(6), 0.0, 1e-9);

    ASSERT_TRUE(calculateTDEE(1698.75, 1.2, &r) == 1);
    ASSERT_NEAR(r, 2038.5, 1e-6);
    ASSERT_TRUE(calculateTDEE(0.0, 1.2, &r) == 0);

    ASSERT_TRUE(calculateHealthyWeightRange(175.0, &lo, &hi) == 1);
    ASSERT_NEAR(lo, 56.65625, 1e-6);
    ASSERT_NEAR(hi, 76.25625, 1e-6);

    ASSERT_NEAR(estimateWaterIntake(70.0), 2100.0, 1e-6);
}

static void testConverterModule(void) {
    double r = 0.0;

    /* Length: 1=mm, 2=cm, 3=m, 4=km, 5=in, 6=ft */
    ASSERT_TRUE(convertLength(1.0, 4, 3, &r) == 1);
    ASSERT_NEAR(r, 1000.0, 1e-9);
    ASSERT_TRUE(convertLength(100.0, 2, 3, &r) == 1);
    ASSERT_NEAR(r, 1.0, 1e-9);
    ASSERT_TRUE(convertLength(1.0, 5, 2, &r) == 1);
    ASSERT_NEAR(r, 2.54, 1e-9);
    ASSERT_TRUE(convertLength(1.0, 6, 3, &r) == 1);
    ASSERT_NEAR(r, 0.3048, 1e-9);
    ASSERT_TRUE(convertLength(1.0, 0, 3, &r) == 0);

    /* Mass: 2=g, 3=kg, 6=lb */
    ASSERT_TRUE(convertMass(5.0, 3, 2, &r) == 1);
    ASSERT_NEAR(r, 5000.0, 1e-9);
    ASSERT_TRUE(convertMass(1000.0, 2, 3, &r) == 1);
    ASSERT_NEAR(r, 1.0, 1e-9);
    ASSERT_TRUE(convertMass(1.0, 6, 3, &r) == 1);
    ASSERT_NEAR(r, 0.45359237, 1e-9);

    /* Temperature: 1=C, 2=F, 3=K */
    ASSERT_TRUE(convertTemperature(0.0, 1, 2, &r) == 1);
    ASSERT_NEAR(r, 32.0, 1e-9);
    ASSERT_TRUE(convertTemperature(100.0, 1, 2, &r) == 1);
    ASSERT_NEAR(r, 212.0, 1e-9);
    ASSERT_TRUE(convertTemperature(0.0, 1, 3, &r) == 1);
    ASSERT_NEAR(r, 273.15, 1e-9);
    ASSERT_TRUE(convertTemperature(32.0, 2, 1, &r) == 1);
    ASSERT_NEAR(r, 0.0, 1e-9);
    ASSERT_TRUE(convertTemperature(0.0, 3, 1, &r) == 1);
    ASSERT_NEAR(r, -273.15, 1e-9);
    ASSERT_TRUE(convertTemperature(-300.0, 1, 2, &r) == 0);
    ASSERT_TRUE(convertTemperature(-460.0, 2, 1, &r) == 0);
    ASSERT_TRUE(convertTemperature(-1.0, 3, 1, &r) == 0);
    ASSERT_TRUE(convertTemperature(98.6, 2, 2, &r) == 1);
    ASSERT_NEAR(r, 98.6, 1e-12);

    /* Area: 2=cm2, 3=m2, 7=acre, 8=ha */
    ASSERT_TRUE(convertArea(1.0, 3, 2, &r) == 1);
    ASSERT_NEAR(r, 10000.0, 1e-9);
    ASSERT_TRUE(convertArea(1.0, 8, 3, &r) == 1);
    ASSERT_NEAR(r, 10000.0, 1e-9);
    ASSERT_TRUE(convertArea(1.0, 7, 3, &r) == 1);
    ASSERT_NEAR(r, 4046.8564224, 1e-7);

    /* Volume: 1=mL, 2=L, 3=m3, 4=US gal */
    ASSERT_TRUE(convertVolume(1.0, 2, 1, &r) == 1);
    ASSERT_NEAR(r, 1000.0, 1e-9);
    ASSERT_TRUE(convertVolume(1.0, 3, 2, &r) == 1);
    ASSERT_NEAR(r, 1000.0, 1e-9);
    ASSERT_TRUE(convertVolume(1.0, 4, 2, &r) == 1);
    ASSERT_NEAR(r, 3.785411784, 1e-9);

    /* Time: 1=s, 2=min, 3=hr, 4=day */
    ASSERT_TRUE(convertTime(2.0, 3, 2, &r) == 1);
    ASSERT_NEAR(r, 120.0, 1e-9);
    ASSERT_TRUE(convertTime(1.0, 4, 3, &r) == 1);
    ASSERT_NEAR(r, 24.0, 1e-9);
    ASSERT_TRUE(convertTime(90.0, 1, 2, &r) == 1);
    ASSERT_NEAR(r, 1.5, 1e-9);

    /* Speed: 1=m/s, 2=km/h, 3=mph */
    ASSERT_TRUE(convertSpeed(36.0, 2, 1, &r) == 1);
    ASSERT_NEAR(r, 10.0, 1e-9);
    ASSERT_TRUE(convertSpeed(1.0, 3, 1, &r) == 1);
    ASSERT_NEAR(r, 0.44704, 1e-9);
    ASSERT_TRUE(convertSpeed(10.0, 1, 2, &r) == 1);
    ASSERT_NEAR(r, 36.0, 1e-9);

    /* Data Storage: 2=kB/KiB, 3=MB/MiB, 4=GB/GiB */
    ASSERT_TRUE(convertDataStorage(1.0, 3, 2, STORAGE_DECIMAL_SI, &r) == 1);
    ASSERT_NEAR(r, 1000.0, 1e-9);
    ASSERT_TRUE(convertDataStorage(1.0, 4, 3, STORAGE_DECIMAL_SI, &r) == 1);
    ASSERT_NEAR(r, 1000.0, 1e-9);
    ASSERT_TRUE(convertDataStorage(1.0, 3, 2, STORAGE_BINARY_IEC, &r) == 1);
    ASSERT_NEAR(r, 1024.0, 1e-9);
    ASSERT_TRUE(convertDataStorage(-1.0, 3, 2, STORAGE_DECIMAL_SI, &r) == 0);
}

static void testHistoryModule(void) {
    remove(HISTORY_FILE);

    ASSERT_TRUE(saveHistory("Math", "Addition", "20 + 30", "50") == 1);
    ASSERT_TRUE(saveHistory("Health", "BMI", "70.00 kg, 175.00 cm", "22.86") == 1);
    ASSERT_TRUE(saveHistory("Conversion", "Length", "1 km to m", "1000 m") == 1);

    FILE *fp = fopen(HISTORY_FILE, "r");
    ASSERT_TRUE(fp != NULL);
    if (fp != NULL) {
        char buf[256];
        int lines = 0;
        while (fgets(buf, sizeof(buf), fp) != NULL) {
            lines++;
        }
        fclose(fp);
        ASSERT_TRUE(lines == 3);
    }

    ASSERT_TRUE(clearHistory() == 1);
    fp = fopen(HISTORY_FILE, "r");
    ASSERT_TRUE(fp != NULL);
    if (fp != NULL) {
        int ch = fgetc(fp);
        fclose(fp);
        ASSERT_TRUE(ch == EOF);
    }

    remove(HISTORY_FILE);
}

int main(void) {
    testMathModule();
    testHealthModule();
    testConverterModule();
    testHistoryModule();

    printf("\nSmartCalc Test Summary: %d / %d assertions passed.\n",
           testsRun - testsFailed, testsRun);

    return (testsFailed == 0) ? 0 : 1;
}
