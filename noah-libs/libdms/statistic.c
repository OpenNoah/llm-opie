/* Statistics of a list of numbers. */

#include <math.h>
#include <stdlib.h>

#include "dmsgeometry.h"

/* The most frequent values (allocated), *count of them. */
double *CalculatePlural(double *data, int n, int *count)
{
#ifdef __mips__
    double value[n];
    int times[n];
#else
    double *value = (double *)malloc((n > 0 ? n : 1) * sizeof(double));
    int *times = (int *)malloc((n > 0 ? n : 1) * sizeof(int));
#endif

#include "dmshostinit.h"
    double *r;
    int i, j, k = 0, max = 1;
    for (i = 0; i < n; i++) {
        for (j = 0; j < k; j++) {
            if (data[i] == value[j]) {
                times[j]++;
                if (times[j] > max)
                    max = times[j];
                break;
            }
        }
        if (k == j) {
            times[k] = 1;
            value[k] = data[i];
            k++;
        }
    }
    *count = 0;
    for (i = 0; i < k; i++)
        if (times[i] == max)
            (*count)++;
    r = (double *)malloc(*count * sizeof(double));
    j = 0;
    for (i = 0; i < k; i++)
        if (times[i] == max)
            r[j++] = value[i];
#ifndef __mips__
    free(value);
    free(times);
#endif
    return r;
}

/* type: 1 and 2 mean, 3 median, 4 variance, 5 standard deviation, 6 range, 7 sum of the squares */
double CalculateArithmeticAverage(double *data, int n, int type)
{
    double sorted[n];
    double s = 0, mean, t;
    int i, j, k, min, max;
    switch (type) {
    case 0:
        return 0;
    case 1:
        for (i = 0; i < n; i++)
            s += data[i];
        return s / n;
    case 2:
        for (i = 0; i < n; i++)
            s += data[i];
        return s / n;
    case 3:
        for (i = 0; i < n; i++)
            sorted[i] = data[i];
        for (i = 0; i < n - 1; i++) {
            k = i;
            for (j = i; j < n; j++)
                if (sorted[j] > sorted[k])
                    k = j;
            t = sorted[i];
            sorted[i] = sorted[k];
            sorted[k] = t;
        }
        if (n % 2 == 1)
            return sorted[(n - 1) / 2];
        return (sorted[n / 2] + sorted[n / 2 - 1]) / 2;
    case 4:
        for (i = 0; i < n; i++)
            s += data[i];
        mean = s / n;
        s = 0;
        for (i = 0; i < n; i++)
            s += (data[i] - mean) * (data[i] - mean);
        return s / n;
    case 5:
        for (i = 0; i < n; i++)
            s += data[i];
        mean = s / n;
        s = 0;
        for (i = 0; i < n; i++)
            s += (data[i] - mean) * (data[i] - mean);
        return sqrt(s / n);
    case 6:
        max = 0;
        min = 0;
        for (i = 1; i < n; i++) {
            if (data[i] > data[max])
                max = i;
            else if (data[i] < data[min])
                min = i;
        }
        return data[max] - data[min];
    case 7:
        for (i = 0; i < n; i++)
            s += data[i] * data[i];
        return s;
    }
    return 0;
}
