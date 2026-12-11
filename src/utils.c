#include "utils.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

void formatDoubleTrimmed(double value, char *buf, size_t size) {
    if (size == 0) {
        return;
    }

    if (fabs(value) < 1e-12) {
        value = 0.0;
    }

    if (value != 0.0 && (fabs(value) >= 1e12 || fabs(value) < 1e-6)) {
        snprintf(buf, size, "%.8g", value);
        return;
    }

    snprintf(buf, size, "%.8f", value);

    char *dot = strchr(buf, '.');
    if (dot != NULL) {
        char *end = buf + strlen(buf) - 1;
        while (end > dot && *end == '0') {
            *end = '\0';
            end--;
        }
        if (end == dot) {
            *dot = '\0';
        }
    }
}
