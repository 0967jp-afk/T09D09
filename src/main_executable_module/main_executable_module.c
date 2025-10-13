#include <stdio.h>
#include <stdlib.h>
#include "../data_libs/data_io.h"
#include "../data_module/data_process.h"
#include "../yet_another_decision_module/decision.h"

int main()  // Изменено с void на int
{
    double *data;
    int n;

    // Ввод количества элементов
    printf("LOAD DATA...\n");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("n/a");
        return 1;  // Возвращаем код ошибки
    }

    // Выделение памяти
    data = (double*)malloc(n * sizeof(double));
    if (data == NULL) {
        printf("n/a");
        return 1;  // Возвращаем код ошибки
    }

    printf("LOAD DATA...\n");
    input(data, n);

    printf("RAW DATA:\n\t");
    output(data, n);

    printf("\nNORMALIZED DATA:\n\t");
    if (normalization(data, n)) {
        output(data, n);
    } else {
        printf("ERROR");
    }
    
    printf("\nSORTED NORMALIZED DATA:\n\t");
    // Временная заглушка для сортировки
    // sort(data, n);
    output(data, n);
    
    printf("\nFINAL DECISION:\n\t");
    if (make_decision(data, n)) {
        printf("YES");
    } else {
        printf("NO");
    }
    
    // Освобождение памяти
    free(data);
    
    return 0;  // Успешное завершение
}