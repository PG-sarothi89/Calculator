#ifndef HEALTH_H
#define HEALTH_H

#define HEALTH_MIN_AGE 1
#define HEALTH_MAX_AGE 120
#define HEALTH_MIN_WEIGHT_KG 1.0
#define HEALTH_MAX_WEIGHT_KG 500.0
#define HEALTH_MIN_HEIGHT_CM 50.0
#define HEALTH_MAX_HEIGHT_CM 280.0

struct HealthInput {
    int age;
    double weight_kg;
    double height_cm;
    char sex;
};

void healthMenu(void);

int calculateBMI(double weight_kg, double height_cm, double *bmi);
const char *getBMICategory(double bmi);
int calculateBMR(const struct HealthInput *input, double *bmr);
double getActivityFactor(int activityChoice);
int calculateTDEE(double bmr, double activityFactor, double *tdee);
int calculateHealthyWeightRange(double height_cm,
                                double *lower_kg,
                                double *upper_kg);
double estimateWaterIntake(double weight_kg);

#endif /* HEALTH_H */
