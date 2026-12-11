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

void formatULL(unsigned long long value, char *buf, size_t size) {
    if (size == 0) {
        return;
    }

    char tmp[32];
    size_t len = 0;
    do {
        tmp[len++] = (char)('0' + (value % 10ULL));
        value /= 10ULL;
    } while (value > 0ULL && len < sizeof(tmp));

    size_t out = 0;
    while (len > 0 && out + 1 < size) {
        buf[out++] = tmp[--len];
    }
    buf[out] = '\0';
}

void formatLongLong(long long value, char *buf, size_t size) {
    if (size == 0) {
        return;
    }

    if (value < 0) {
        if (size == 1) {
            buf[0] = '\0';
            return;
        }
        buf[0] = '-';
        unsigned long long mag = (unsigned long long)(-(value + 1)) + 1ULL;
        formatULL(mag, buf + 1, size - 1);
    } else {
        formatULL((unsigned long long)value, buf, size);
    }
}
