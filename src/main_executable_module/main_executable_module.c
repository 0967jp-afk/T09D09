#include <stdio.h>
#include <stdlib.h>



#ifdef USE_MACRO_IO
    #include "../data_libs/data_io_macro.h"
#else
    #include "../data_libs/data_io.h"
#endif

#include "../data_module/data_process.h"
#include "../yet_another_decision_module/decision.h"


#ifndef USE_MACRO_IO
void input(double *data, int n);
void output(double *data, int n);
#endif

int main() {
    double *data;
    int n;


    printf("LOAD DATA...\n");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("n/a");
        return 1;
    }


    data = (double*)malloc(n * sizeof(double));
    if (data == NULL) {
        printf("n/a");
        return 1;
    }

    printf("LOAD DATA...\n");
    
#ifdef USE_MACRO_IO
    INPUT_DOUBLE(data, n);
#else
    input(data, n);
#endif

    printf("RAW DATA:\n\t");
    
#ifdef USE_MACRO_IO
    OUTPUT_DOUBLE(data, n);
#else
    output(data, n);
#endif

    printf("\nNORMALIZED DATA:\n\t");
    if (normalization(data, n)) {
#ifdef USE_MACRO_IO
        OUTPUT_DOUBLE(data, n);
#else
        output(data, n);
#endif
    } else {
        printf("ERROR");
    }
    
    printf("\nSORTED NORMALIZED DATA:\n\t");
#ifdef USE_MACRO_IO
    OUTPUT_DOUBLE(data, n);
#else
    output(data, n);
#endif
    
    printf("\nFINAL DECISION:\n\t");
    if (make_decision(data, n)) {
        printf("YES");
    } else {
        printf("NO");
    }
    
    free(data);
    return 0;
}