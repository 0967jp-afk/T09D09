#ifndef DATA_IO_MACRO_H
#define DATA_IO_MACRO_H

#include <stdio.h>

#define INPUT(data, n, type, format) \
    do { \
        for (int i = 0; i < n; i++) { \
            if (scanf(format, &data[i]) != 1) { \
                data[i] = (type)0; \
            } \
        } \
    } while(0)

#define OUTPUT(data, n, type, format) \
    do { \
        for (int i = 0; i < n; i++) { \
            printf(format, data[i]); \
            if (i < n - 1) { \
                printf(" "); \
            } \
        } \
    } while(0)


#define INPUT_DOUBLE(data, n) INPUT(data, n, double, "%lf")
#define OUTPUT_DOUBLE(data, n) OUTPUT(data, n, double, "%.2lf")

#endif