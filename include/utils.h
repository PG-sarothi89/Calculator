#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

/* Formats a finite double with up to 8 decimal places, trimming trailing zeros. */
void formatDoubleTrimmed(double value, char *buf, size_t size);

/* Formats a signed 64-bit integer without relying on platform %lld support. */
void formatLongLong(long long value, char *buf, size_t size);

/* Formats an unsigned 64-bit integer without relying on platform %llu support. */
void formatULL(unsigned long long value, char *buf, size_t size);

#endif /* UTILS_H */
