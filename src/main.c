#include "converter.h"
#include "health.h"
#include "history.h"
#include "input.h"
#include "mathematical.h"

#include <stdio.h>

static void showAbout(void) {
    printf("\n================ ABOUT SMARTCALC ================\n");
    printf("Project Name : SmartCalc - Multi-Functional Calculator\n");
    printf("Version      : 1.0\n");
    printf("Tagline      : Beyond Ordinary Calculations.\n");
    printf("Language     : C (C11 Standard)\n");
    printf("Purpose      : Modular console calculator combining mathematics,\n");
    printf("               health estimates, unit conversions, and history.\n");
    printf("Main Modules :\n");
    printf("  1. Mathematical Calculator (arithmetic, powers, roots, %% ,\n");
    printf("     factorial, GCD/LCM, primes, trigonometry, logarithms)\n");
    printf("  2. Health Calculator (BMI, BMR, TDEE, healthy weight, water)\n");
    printf("  3. Unit Converter (length, mass, temperature, area, volume,\n");
    printf("     time, speed, decimal & binary digital storage)\n");
    printf("  4. Persistent Calculation History (data/history.txt)\n");
    printf("Developer    : SmartCalc C Engineering Team\n");
    printf("Disclaimer   : Health outputs are educational estimates only and\n");
    printf("               are not medical diagnoses or prescriptions.\n");
    printf("=================================================\n");
}

static void mainMenu(void) {
    int choice = -1;

    do {
        printf("\n================================================\n");
        printf("                    SMARTCALC\n");
        printf("          MULTI-FUNCTIONAL CALCULATOR\n");
        printf("================================================\n");
        printf("1. Mathematical Calculator\n");
        printf("2. Health Calculator\n");
        printf("3. Unit Converter\n");
        printf("4. Calculation History\n");
        printf("5. About SmartCalc\n");
        printf("0. Exit\n");
        printf("------------------------------------------------\n");

        if (!readChoice("Enter your choice: ", 0, 5, &choice)) {
            break;
        }

        switch (choice) {
            case 1: mathematicalMenu(); break;
            case 2: healthMenu();       break;
            case 3: converterMenu();    break;
            case 4: historyMenu();      break;
            case 5: showAbout();        break;
            case 0: break;
        }
    } while (choice != 0);

    printf("\nThank you for using SmartCalc. Goodbye!\n");
}

int main(void) {
    mainMenu();
    return 0;
}
