#include "stats.h"
#include <math.h>

/* mean = sum / n. using a pointer p to walk instead of values[i] */
double stats_mean(const double *values, size_t n)
{
    if (n == 0) return 0.0;

    double sum = 0.0;
    const double *end = values + n;
    for (const double *p = values; p < end; ++p) {
        sum += *p;
    }
    return sum / (double)n;
}

double stats_min(const double *values, size_t n)
{
    if (n == 0) return 0.0;

    double smallest = values[0];
    const double *end = values + n;
    for (const double *p = values + 1; p < end; ++p) {
        if (*p < smallest) smallest = *p;
    }
    return smallest;
}

double stats_max(const double *values, size_t n)
{
    if (n == 0) return 0.0;

    double largest = values[0];
    const double *end = values + n;
    for (const double *p = values + 1; p < end; ++p) {
        if (*p > largest) largest = *p;
    }
    return largest;
}
