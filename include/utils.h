#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

/* Formats a finite double with up to 8 decimal places, trimming trailing zeros. */
void formatDoubleTrimmed(double value, char *buf, size_t size);

#endif /* UTILS_H */
