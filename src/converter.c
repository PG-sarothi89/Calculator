#include "converter.h"
#include "history.h"
#include "input.h"
#include "utils.h"

#include <math.h>
#include <stdio.h>

#define TEMP_EPSILON 1e-9

struct UnitDef {
    const char *name;
    const char *label;
    double factorToBase;
};

/* Centralized conversion factor tables (base unit factor = 1.0) */

static const struct UnitDef LENGTH_UNITS[] = {
    {"Millimeter", "mm", 0.001},
    {"Centimeter", "cm", 0.01},
    {"Meter",      "m",  1.0},
    {"Kilometer",  "km", 1000.0},
    {"Inch",       "in", 0.0254},
    {"Foot",       "ft", 0.3048},
    {"Yard",       "yd", 0.9144},
    {"Mile",       "mi", 1609.344}
};

static const struct UnitDef MASS_UNITS[] = {
    {"Milligram",    "mg", 0.000001},
    {"Gram",         "g",  0.001},
    {"Kilogram",     "kg", 1.0},
    {"Metric tonne", "t",  1000.0},
    {"Ounce",        "oz", 0.028349523125},
    {"Pound",        "lb", 0.45359237}
};

static const struct UnitDef AREA_UNITS[] = {
    {"Square millimeter", "mm2",  0.000001},
    {"Square centimeter", "cm2",  0.0001},
    {"Square meter",      "m2",   1.0},
    {"Square kilometer",  "km2",  1000000.0},
    {"Square foot",       "ft2",  0.09290304},
    {"Square yard",       "yd2",  0.83612736},
    {"Acre",              "acre", 4046.8564224},
    {"Hectare",           "ha",   10000.0}
};

static const struct UnitDef VOLUME_UNITS[] = {
    {"Milliliter",     "mL",       0.001},
    {"Liter",          "L",        1.0},
    {"Cubic meter",    "m3",       1000.0},
    {"US liquid gallon", "US gal", 3.785411784},
    {"US liquid quart",  "US qt",  0.946352946},
    {"US fluid ounce", "US fl oz", 0.0295735295625}
};

static const struct UnitDef TIME_UNITS[] = {
    {"Second", "s",   1.0},
    {"Minute", "min", 60.0},
    {"Hour",   "hr",  3600.0},
    {"Day",    "day", 86400.0}
};

static const struct UnitDef SPEED_UNITS[] = {
    {"Meter/second",   "m/s",  1.0},
    {"Kilometer/hour", "km/h", 1.0 / 3.6},
    {"Mile/hour",      "mph",  0.44704},
    {"Knot",           "knot", 1852.0 / 3600.0}
};

static const struct UnitDef STORAGE_SI_UNITS[] = {
    {"Byte",     "B",  1.0},
    {"Kilobyte", "kB", 1000.0},
    {"Megabyte", "MB", 1000000.0},
    {"Gigabyte", "GB", 1000000000.0},
    {"Terabyte", "TB", 1000000000000.0}
};

static const struct UnitDef STORAGE_IEC_UNITS[] = {
    {"Byte",     "B",   1.0},
    {"Kibibyte", "KiB", 1024.0},
    {"Mebibyte", "MiB", 1048576.0},
    {"Gibibyte", "GiB", 1073741824.0},
    {"Tebibyte", "TiB", 1099511627776.0}
};

static const struct UnitDef TEMP_UNITS[] = {
    {"Celsius",    "C", 0.0},
    {"Fahrenheit", "F", 0.0},
    {"Kelvin",     "K", 0.0}
};

#define ARRAY_LEN(arr) ((int)(sizeof(arr) / sizeof((arr)[0])))

static int convertByTable(double value, int fromUnit, int toUnit,
                          const struct UnitDef *units, int count,
                          double *result) {
    if (result == NULL || !isfinite(value)) {
        return 0;
    }
    if (fromUnit < 1 || fromUnit > count || toUnit < 1 || toUnit > count) {
        return 0;
    }

    if (fromUnit == toUnit) {
        *result = value;
        return 1;
    }

    double baseVal = value * units[fromUnit - 1].factorToBase;
    if (!isfinite(baseVal)) {
        return 0;
    }

    double converted = baseVal / units[toUnit - 1].factorToBase;
    if (!isfinite(converted)) {
        return 0;
    }

    *result = converted;
    return 1;
}

int convertLength(double value, int fromUnit, int toUnit, double *result) {
    return convertByTable(value, fromUnit, toUnit,
                          LENGTH_UNITS, ARRAY_LEN(LENGTH_UNITS), result);
}

int convertMass(double value, int fromUnit, int toUnit, double *result) {
    return convertByTable(value, fromUnit, toUnit,
                          MASS_UNITS, ARRAY_LEN(MASS_UNITS), result);
}

int convertArea(double value, int fromUnit, int toUnit, double *result) {
    return convertByTable(value, fromUnit, toUnit,
                          AREA_UNITS, ARRAY_LEN(AREA_UNITS), result);
}

int convertVolume(double value, int fromUnit, int toUnit, double *result) {
    return convertByTable(value, fromUnit, toUnit,
                          VOLUME_UNITS, ARRAY_LEN(VOLUME_UNITS), result);
}

int convertTime(double value, int fromUnit, int toUnit, double *result) {
    return convertByTable(value, fromUnit, toUnit,
                          TIME_UNITS, ARRAY_LEN(TIME_UNITS), result);
}

int convertSpeed(double value, int fromUnit, int toUnit, double *result) {
    return convertByTable(value, fromUnit, toUnit,
                          SPEED_UNITS, ARRAY_LEN(SPEED_UNITS), result);
}

int convertDataStorage(double value, int fromUnit, int toUnit,
                       int system, double *result) {
    if (value < 0.0) {
        return 0;
    }
    if (system == STORAGE_DECIMAL_SI) {
        return convertByTable(value, fromUnit, toUnit,
                              STORAGE_SI_UNITS, ARRAY_LEN(STORAGE_SI_UNITS), result);
    }
    if (system == STORAGE_BINARY_IEC) {
        return convertByTable(value, fromUnit, toUnit,
                              STORAGE_IEC_UNITS, ARRAY_LEN(STORAGE_IEC_UNITS), result);
    }
    return 0;
}

int convertTemperature(double value, int fromUnit, int toUnit, double *result) {
    if (result == NULL || !isfinite(value)) {
        return 0;
    }
    if (fromUnit < 1 || fromUnit > 3 || toUnit < 1 || toUnit > 3) {
        return 0;
    }

    double celsius = 0.0;
    switch (fromUnit) {
        case 1: /* Celsius */
            if (value < -273.15 - TEMP_EPSILON) {
                return 0;
            }
            celsius = (value < -273.15) ? -273.15 : value;
            break;
        case 2: /* Fahrenheit */
            if (value < -459.67 - TEMP_EPSILON) {
                return 0;
            }
            celsius = ((value < -459.67 ? -459.67 : value) - 32.0) * 5.0 / 9.0;
            break;
        case 3: /* Kelvin */
            if (value < 0.0 - TEMP_EPSILON) {
                return 0;
            }
            celsius = (value < 0.0 ? 0.0 : value) - 273.15;
            break;
    }

    if (fromUnit == toUnit) {
        *result = value;
        return 1;
    }

    double converted = 0.0;
    switch (toUnit) {
        case 1: converted = celsius; break;
        case 2: converted = (celsius * 9.0 / 5.0) + 32.0; break;
        case 3: converted = celsius + 273.15; break;
    }

    if (!isfinite(converted)) {
        return 0;
    }

    *result = converted;
    return 1;
}

static void printUnitChoices(const struct UnitDef *units, int count) {
    for (int i = 0; i < count; i++) {
        printf("%d. %s (%s)\n", i + 1, units[i].name, units[i].label);
    }
}

typedef int (*TableConvertFn)(double, int, int, double *);

static void reportConversionResult(const char *categoryName,
                                   double value, double result,
                                   const char *fromLbl, const char *toLbl) {
    char inVal[64], outVal[64], inBuf[128], outBuf[96];

    formatDoubleTrimmed(value, inVal, sizeof(inVal));
    formatDoubleTrimmed(result, outVal, sizeof(outVal));
    snprintf(inBuf, sizeof(inBuf), "%s %s to %s", inVal, fromLbl, toLbl);
    snprintf(outBuf, sizeof(outBuf), "%s %s", outVal, toLbl);

    printf("Result: %s %s = %s\n", inVal, fromLbl, outBuf);
    saveHistory("Conversion", categoryName, inBuf, outBuf);
}

static void runTableConverter(const char *categoryName,
                              const struct UnitDef *units,
                              int count,
                              TableConvertFn convertFn,
                              int rejectNegative) {
    do {
        double value = 0.0, result = 0.0;
        int fromUnit = 0, toUnit = 0;

        printf("\n--- %s Conversion ---\n", categoryName);
        printUnitChoices(units, count);

        for (;;) {
            if (!readDouble("Enter value to convert: ", &value)) {
                return;
            }
            if (rejectNegative && value < 0.0) {
                printf("Error: Value cannot be negative for %s conversion.\n", categoryName);
                continue;
            }
            break;
        }
        if (!readChoice("Select source unit: ", 1, count, &fromUnit) ||
            !readChoice("Select destination unit: ", 1, count, &toUnit)) {
            return;
        }

        if (!convertFn(value, fromUnit, toUnit, &result)) {
            printf("Error: Conversion overflowed representable range.\n");
        } else {
            reportConversionResult(categoryName, value, result,
                                   units[fromUnit - 1].label,
                                   units[toUnit - 1].label);
        }
    } while (readConfirmation("\nPerform another conversion in this category? (y/n): "));
}

static void handleTemperature(void) {
    do {
        double value = 0.0, result = 0.0;
        int fromUnit = 0, toUnit = 0;

        printf("\n--- Temperature Conversion ---\n");
        printUnitChoices(TEMP_UNITS, ARRAY_LEN(TEMP_UNITS));

        if (!readDouble("Enter temperature value: ", &value) ||
            !readChoice("Select source unit: ", 1, 3, &fromUnit) ||
            !readChoice("Select destination unit: ", 1, 3, &toUnit)) {
            return;
        }

        if (!convertTemperature(value, fromUnit, toUnit, &result)) {
            printf("Error: Temperature cannot be below absolute zero (-273.15 C / -459.67 F / 0 K).\n");
        } else {
            reportConversionResult("Temperature", value, result,
                                   TEMP_UNITS[fromUnit - 1].label,
                                   TEMP_UNITS[toUnit - 1].label);
        }
    } while (readConfirmation("\nPerform another temperature conversion? (y/n): "));
}

static int convertDecimalStorageWrapper(double v, int f, int t, double *r) {
    return convertDataStorage(v, f, t, STORAGE_DECIMAL_SI, r);
}

static int convertBinaryStorageWrapper(double v, int f, int t, double *r) {
    return convertDataStorage(v, f, t, STORAGE_BINARY_IEC, r);
}

static void handleDataStorage(void) {
    int sysChoice = 0;
    printf("\n--- Digital Storage Conversion ---\n");
    printf("1. Decimal (SI: 1 kB = 1000 B, MB, GB, TB)\n");
    printf("2. Binary (IEC: 1 KiB = 1024 B, MiB, GiB, TiB)\n");
    printf("0. Back\n");

    if (!readChoice("Select storage system: ", 0, 2, &sysChoice) ||
        sysChoice == 0) {
        return;
    }

    if (sysChoice == STORAGE_DECIMAL_SI) {
        runTableConverter("Data Storage (Decimal SI)",
                          STORAGE_SI_UNITS, ARRAY_LEN(STORAGE_SI_UNITS),
                          convertDecimalStorageWrapper, 1);
    } else {
        runTableConverter("Data Storage (Binary IEC)",
                          STORAGE_IEC_UNITS, ARRAY_LEN(STORAGE_IEC_UNITS),
                          convertBinaryStorageWrapper, 1);
    }
}

void converterMenu(void) {
    int choice = -1;

    do {
        printf("\n================= UNIT CONVERTER ================\n");
        printf("1. Length\n");
        printf("2. Weight / Mass\n");
        printf("3. Temperature\n");
        printf("4. Area\n");
        printf("5. Volume\n");
        printf("6. Time\n");
        printf("7. Speed\n");
        printf("8. Digital Storage\n");
        printf("0. Back to Main Menu\n");
        printf("=================================================\n");

        if (!readChoice("Enter your choice: ", 0, 8, &choice)) {
            return;
        }

        switch (choice) {
            case 1:
                runTableConverter("Length", LENGTH_UNITS,
                                  ARRAY_LEN(LENGTH_UNITS), convertLength, 0);
                break;
            case 2:
                runTableConverter("Weight / Mass", MASS_UNITS,
                                  ARRAY_LEN(MASS_UNITS), convertMass, 0);
                break;
            case 3:
                handleTemperature();
                break;
            case 4:
                runTableConverter("Area", AREA_UNITS,
                                  ARRAY_LEN(AREA_UNITS), convertArea, 0);
                break;
            case 5:
                runTableConverter("Volume", VOLUME_UNITS,
                                  ARRAY_LEN(VOLUME_UNITS), convertVolume, 0);
                break;
            case 6:
                runTableConverter("Time", TIME_UNITS,
                                  ARRAY_LEN(TIME_UNITS), convertTime, 0);
                break;
            case 7:
                runTableConverter("Speed", SPEED_UNITS,
                                  ARRAY_LEN(SPEED_UNITS), convertSpeed, 0);
                break;
            case 8:
                handleDataStorage();
                break;
            case 0:
                break;
        }
    } while (choice != 0);
}
