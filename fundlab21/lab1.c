#include <stdio.h>
#include <stdarg.h>
#include "lab1.h"

int main() {

    determFrac(2, 4, 0.5, 0.375, 0.3125, 0.25);
    printf("\n");

    determFrac(2, 4, 0.333, 0.2, 0.1, 0.285714285714);
    printf("\n");

    determFrac(36, 3, 0.5, 0.2, 0.04);
    printf("\n");

    determFrac(12, 1, 0.125);
    printf("\n");

    determFrac(14, 3, 0.1, 0.5, 0.2);
    printf("\n");

    determFrac(5, 4, 0.2, 0.12, 0.056, 0.5);
    printf("\n");

    determFrac(9, 3, 0.25, 0.5, 0.2);
    printf("\n");

    determFrac(5, 2, 0.0, 1.0);
    printf("\n");

    determFrac(100, 4, 0.3, 0.9, 0.4, 0.125);
    printf("\n");

    determFrac(5, 2, -0.01, 0.034);
    printf("\n");

    return 0;
}