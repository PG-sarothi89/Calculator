#include "health.h"
#include "history.h"
#include "input.h"

#include <ctype.h>
#include <math.h>
#include <stdio.h>

static int isValidWeight(double weight_kg) {
    return isfinite(weight_kg) &&
           weight_kg >= HEALTH_MIN_WEIGHT_KG &&
           weight_kg <= HEALTH_MAX_WEIGHT_KG;
}

static int isValidHeight(double height_cm) {
    return isfinite(height_cm) &&
           height_cm >= HEALTH_MIN_HEIGHT_CM &&
           height_cm <= HEALTH_MAX_HEIGHT_CM;
}

static int isValidAge(int age) {
    return age >= HEALTH_MIN_AGE && age <= HEALTH_MAX_AGE;
}

static int promptWeight(double *weight_kg) {
    for (;;) {
        if (!readDouble("Enter weight (kg): ", weight_kg)) {
            return 0;
        }
        if (!isValidWeight(*weight_kg)) {
            printf("Error: Software validation limit for weight is %.1f to %.1f kg (not a medical limit).\n",
                   HEALTH_MIN_WEIGHT_KG, HEALTH_MAX_WEIGHT_KG);
            continue;
        }
        return 1;
    }
}

static int promptHeight(double *height_cm) {
    for (;;) {
        if (!readDouble("Enter height (cm): ", height_cm)) {
            return 0;
        }
        if (!isValidHeight(*height_cm)) {
            printf("Error: Software validation limit for height is %.1f to %.1f cm (not a medical limit).\n",
                   HEALTH_MIN_HEIGHT_CM, HEALTH_MAX_HEIGHT_CM);
            continue;
        }
        return 1;
    }
}

static int promptAge(int *age) {
    for (;;) {
        if (!readInt("Enter age (years): ", age)) {
            return 0;
        }
        if (!isValidAge(*age)) {
            printf("Error: Software validation limit for age is %d to %d years (not a medical limit).\n",
                   HEALTH_MIN_AGE, HEALTH_MAX_AGE);
            continue;
        }
        return 1;
    }
}

static int promptBmrInputs(struct HealthInput *input) {
    int eqChoice = 0;

    if (!promptWeight(&input->weight_kg) ||
        !promptHeight(&input->height_cm) ||
        !promptAge(&input->age)) {
        return 0;
    }

    printf("\nSelect Mifflin-St Jeor equation:\n");
    printf("1. Male equation\n");
    printf("2. Female equation\n");
    printf("(Note: This equation uses a binary sex constant and is an estimate only.)\n");

    if (!readChoice("Select equation (1-2): ", 1, 2, &eqChoice)) {
        return 0;
    }
    input->sex = (eqChoice == 1) ? 'M' : 'F';
    return 1;
}

int calculateBMI(double weight_kg, double height_cm, double *bmi) {
    if (bmi == NULL || weight_kg <= 0.0 || height_cm <= 0.0 ||
        !isfinite(weight_kg) || !isfinite(height_cm)) {
        return 0;
    }

    double height_m = height_cm / 100.0;
    double value = weight_kg / (height_m * height_m);
    if (!isfinite(value)) {
        return 0;
    }

    *bmi = value;
    return 1;
}

const char *getBMICategory(double bmi) {
    if (bmi < 18.5) {
        return "Underweight range";
    }
    if (bmi < 25.0) {
        return "Healthy / normal range";
    }
    if (bmi < 30.0) {
        return "Overweight range";
    }
    return "Obesity range";
}

int calculateBMR(const struct HealthInput *input, double *bmr) {
    if (input == NULL || bmr == NULL) {
        return 0;
    }
    if (input->age <= 0 || input->weight_kg <= 0.0 || input->height_cm <= 0.0 ||
        !isfinite(input->weight_kg) || !isfinite(input->height_cm)) {
        return 0;
    }

    char sex = (char)toupper((unsigned char)input->sex);
    double constant = 0.0;
    if (sex == 'M') {
        constant = 5.0;
    } else if (sex == 'F') {
        constant = -161.0;
    } else {
        return 0;
    }

    double value = (10.0 * input->weight_kg) + (6.25 * input->height_cm) -
                   (5.0 * (double)input->age) + constant;
    if (!isfinite(value) || value <= 0.0) {
        return 0;
    }

    *bmr = value;
    return 1;
}

double getActivityFactor(int activityChoice) {
    switch (activityChoice) {
        case 1: return 1.200;
        case 2: return 1.375;
        case 3: return 1.550;
        case 4: return 1.725;
        case 5: return 1.900;
        default: return 0.0;
    }
}

static const char *getActivityDescription(int activityChoice) {
    switch (activityChoice) {
        case 1: return "Sedentary (little or no planned exercise)";
        case 2: return "Lightly active (1-3 days/week)";
        case 3: return "Moderately active (3-5 days/week)";
        case 4: return "Very active (6-7 days/week)";
        case 5: return "Extra active (very hard activity / physical routine)";
        default: return "Unknown";
    }
}

int calculateTDEE(double bmr, double activityFactor, double *tdee) {
    if (tdee == NULL || bmr <= 0.0 || activityFactor <= 0.0 ||
        !isfinite(bmr) || !isfinite(activityFactor)) {
        return 0;
    }

    double value = bmr * activityFactor;
    if (!isfinite(value)) {
        return 0;
    }

    *tdee = value;
    return 1;
}

int calculateHealthyWeightRange(double height_cm,
                                double *lower_kg,
                                double *upper_kg) {
    if (lower_kg == NULL || upper_kg == NULL ||
        height_cm <= 0.0 || !isfinite(height_cm)) {
        return 0;
    }

    double height_m = height_cm / 100.0;
    double sq = height_m * height_m;
    *lower_kg = 18.5 * sq;
    *upper_kg = 24.9 * sq;
    return isfinite(*lower_kg) && isfinite(*upper_kg);
}

double estimateWaterIntake(double weight_kg) {
    if (weight_kg <= 0.0 || !isfinite(weight_kg)) {
        return 0.0;
    }
    return weight_kg * 30.0;
}

static void handleBMI(void) {
    do {
        double weight_kg = 0.0, height_cm = 0.0, bmi = 0.0;
        printf("\n--- Body Mass Index (BMI) Calculator ---\n");
        if (!promptWeight(&weight_kg) || !promptHeight(&height_cm)) {
            return;
        }

        if (!calculateBMI(weight_kg, height_cm, &bmi)) {
            printf("Error: Could not calculate BMI from provided values.\n");
        } else {
            const char *category = getBMICategory(bmi);
            char inBuf[96], outBuf[96];

            printf("\nWeight: %.2f kg | Height: %.2f cm\n", weight_kg, height_cm);
            printf("Estimated BMI: %.2f (%s)\n", bmi, category);
            printf("Note: Adult BMI categories are intended for adults (not children/teens).\n");
            printf("BMI is a screening measure only and does not diagnose health or directly measure body fat.\n");

            snprintf(inBuf, sizeof(inBuf), "%.2f kg, %.2f cm", weight_kg, height_cm);
            snprintf(outBuf, sizeof(outBuf), "%.2f (%s)", bmi, category);
            saveHistory("Health", "BMI", inBuf, outBuf);
        }
    } while (readConfirmation("\nCalculate another BMI? (y/n): "));
}

static void handleBMR(void) {
    do {
        struct HealthInput input;
        double bmr = 0.0;
        printf("\n--- Basal Metabolic Rate (BMR) Calculator ---\n");
        if (!promptBmrInputs(&input)) {
            return;
        }

        if (!calculateBMR(&input, &bmr)) {
            printf("Error: Could not compute BMR. Please verify positive inputs.\n");
        } else {
            const char *eqLabel = (input.sex == 'M') ? "Male equation" : "Female equation";
            char inBuf[128], outBuf[64];

            printf("\nInputs: %.2f kg, %.2f cm, %d years (%s)\n",
                   input.weight_kg, input.height_cm, input.age, eqLabel);
            printf("Estimated BMR: %.2f kcal/day\n", bmr);
            printf("Note: Mifflin-St Jeor provides an equation-based estimate, not personalized medical guidance.\n");

            snprintf(inBuf, sizeof(inBuf), "%.2f kg, %.2f cm, %d yrs, %s",
                     input.weight_kg, input.height_cm, input.age, eqLabel);
            snprintf(outBuf, sizeof(outBuf), "%.2f kcal/day", bmr);
            saveHistory("Health", "BMR", inBuf, outBuf);
        }
    } while (readConfirmation("\nCalculate another BMR? (y/n): "));
}

static void handleTDEE(void) {
    do {
        int sourceMode = 0, activityChoice = 0;
        double bmr = 0.0, tdee = 0.0;

        printf("\n--- Total Daily Energy Expenditure (TDEE) Calculator ---\n");
        printf("1. Calculate BMR from personal details (weight, height, age, equation)\n");
        printf("2. Enter a known BMR directly (kcal/day)\n");
        printf("0. Back\n");

        if (!readChoice("Select BMR input method: ", 0, 2, &sourceMode) ||
            sourceMode == 0) {
            return;
        }

        if (sourceMode == 1) {
            struct HealthInput input;
            if (!promptBmrInputs(&input)) {
                return;
            }
            if (!calculateBMR(&input, &bmr)) {
                printf("Error: Invalid inputs for BMR calculation.\n");
                continue;
            }
        } else {
            for (;;) {
                if (!readDouble("Enter BMR (kcal/day): ", &bmr)) {
                    return;
                }
                if (bmr <= 0.0 || bmr > 20000.0) {
                    printf("Error: Please enter a positive BMR between 1 and 20000 kcal/day.\n");
                    continue;
                }
                break;
            }
        }

        printf("\nActivity Level:\n");
        printf("1. Sedentary         (1.200) - Little or no planned exercise\n");
        printf("2. Lightly active    (1.375) - Light exercise 1-3 days/week\n");
        printf("3. Moderately active (1.550) - Moderate exercise 3-5 days/week\n");
        printf("4. Very active       (1.725) - Hard exercise 6-7 days/week\n");
        printf("5. Extra active      (1.900) - Very hard activity / physical routine\n");

        if (!readChoice("Select activity level (1-5): ", 1, 5, &activityChoice)) {
            return;
        }

        double factor = getActivityFactor(activityChoice);
        if (!calculateTDEE(bmr, factor, &tdee)) {
            printf("Error: Failed to calculate TDEE.\n");
        } else {
            const char *desc = getActivityDescription(activityChoice);
            char inBuf[128], outBuf[64];

            printf("\nBMR: %.2f kcal/day\n", bmr);
            printf("Activity: %s (factor %.3f)\n", desc, factor);
            printf("Estimated TDEE: %.2f kcal/day\n", tdee);
            printf("Note: This is an educational estimate, not a prescribed calorie target.\n");

            snprintf(inBuf, sizeof(inBuf), "BMR %.2f kcal/day, factor %.3f", bmr, factor);
            snprintf(outBuf, sizeof(outBuf), "%.2f kcal/day", tdee);
            saveHistory("Health", "TDEE", inBuf, outBuf);
        }
    } while (readConfirmation("\nCalculate another TDEE? (y/n): "));
}

static void handleHealthyWeightRange(void) {
    do {
        double height_cm = 0.0, lower_kg = 0.0, upper_kg = 0.0;
        printf("\n--- Healthy Weight Range Estimate (Adult BMI 18.5 - 24.9) ---\n");
        if (!promptHeight(&height_cm)) {
            return;
        }

        if (!calculateHealthyWeightRange(height_cm, &lower_kg, &upper_kg)) {
            printf("Error: Invalid height for weight range calculation.\n");
        } else {
            char inBuf[64], outBuf[96];
            printf("\nFor height %.2f cm:\n", height_cm);
            printf("Estimated weight range: %.2f kg to %.2f kg\n", lower_kg, upper_kg);
            printf("Note: This is a BMI-derived range for adults only, not a personalized ideal-weight prescription.\n");

            snprintf(inBuf, sizeof(inBuf), "Height %.2f cm", height_cm);
            snprintf(outBuf, sizeof(outBuf), "%.2f kg - %.2f kg", lower_kg, upper_kg);
            saveHistory("Health", "Healthy Weight Range", inBuf, outBuf);
        }
    } while (readConfirmation("\nEstimate another weight range? (y/n): "));
}

static void handleWaterIntake(void) {
    do {
        double weight_kg = 0.0;
        printf("\n--- Daily Water Intake Estimate (Illustrative) ---\n");
        if (!promptWeight(&weight_kg)) {
            return;
        }

        double ml = estimateWaterIntake(weight_kg);
        double liters = ml / 1000.0;
        char inBuf[64], outBuf[96];

        printf("\nFor weight %.2f kg (using 30 mL/kg):\n", weight_kg);
        printf("Estimated daily intake: %.2f mL (%.2f L)\n", ml, liters);
        printf("Note: Illustrative estimate only. Individual fluid needs vary by climate, activity, and health; not medical advice.\n");

        snprintf(inBuf, sizeof(inBuf), "Weight %.2f kg", weight_kg);
        snprintf(outBuf, sizeof(outBuf), "%.2f mL (%.2f L)", ml, liters);
        saveHistory("Health", "Water Intake Estimate", inBuf, outBuf);
    } while (readConfirmation("\nEstimate another water intake? (y/n): "));
}

void healthMenu(void) {
    int choice = -1;

    do {
        printf("\n=============== HEALTH CALCULATOR ===============\n");
        printf("1. Calculate BMI\n");
        printf("2. Calculate BMR\n");
        printf("3. Calculate TDEE\n");
        printf("4. Healthy Weight Range Estimate\n");
        printf("5. Daily Water Intake Estimate\n");
        printf("0. Back to Main Menu\n");
        printf("=================================================\n");

        if (!readChoice("Enter your choice: ", 0, 5, &choice)) {
            return;
        }

        switch (choice) {
            case 1: handleBMI(); break;
            case 2: handleBMR(); break;
            case 3: handleTDEE(); break;
            case 4: handleHealthyWeightRange(); break;
            case 5: handleWaterIntake(); break;
            case 0: break;
        }
    } while (choice != 0);
}
