#ifndef STATS_H
#define STATS_H

#include <stddef.h>

/* basic stats functions. they take a plain double array so i can test them
   on their own without the adc stuff */

double stats_mean(const double *values, size_t n);
double stats_min(const double *values, size_t n);
double stats_max(const double *values, size_t n);
double stats_std_dev(const double *values, size_t n);   /* needs 2 passes */

#endif
