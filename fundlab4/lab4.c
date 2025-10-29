#include <stdio.h> 
#include <stdlib.h>
#include <math.h>
#include "lab4.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Неправильное количество агрументов.\n");
        return INPUT_ERROR;
    }
    double epsilon;
    if (convert(argv[1], &epsilon) != NO_ERRORS) {
        printf("Некорректное значение эпсилон.\n");
        return INPUT_ERROR;
    }
    if (rightEpsilon(epsilon) != NO_ERRORS) {
        printf("Некорректное значение эпсилон/.\n");
        return INPUT_ERROR;
    }
    printf("Решение для e:\n");
    printf("Предел:    %.8f\n", eLimit(epsilon));
    printf("Ряд:       %.8f\n", eSeries(epsilon));
    printf("Уравнение: %.8f\n", newton(eEquation, eEquationD, 2.0, epsilon));
    printf("\n");

    printf("Решение для π:\n");
    printf("Предел:    %.8f\n", piLimit(epsilon));
    printf("Ряд:       %.8f\n", piSeries(epsilon));
    printf("Уравнение: %.8f\n", newton(piEquation, piEquationD, 3.0, epsilon));
    printf("\n");

    printf("Решение для ln(2):\n");
    printf("Предел:    %.8f\n", lnLimit(epsilon));
    printf("Ряд:       %.8f\n", lnSeries(epsilon));
    printf("Уравнение: %.8f\n", newton(lnEquation, lnEquationD, 0.7, epsilon));
    printf("\n");

    printf("Решение для корня из 2:\n");
    printf("Предел:       %.8f\n", sqrtLimit(epsilon));
    printf("Произведение: %.8f\n", sqrtProduct(epsilon));
    printf("Уравнение:    %.8f\n", newton(sqrtEquation, sqrtEquationD, 1.0, epsilon));
    printf("\n");

    printf("Решение для γ:\n");
    printf("Предел:    %.8f\n", gammaLimit(epsilon));
    printf("Ряд:       %.8f\n", gammaSeries(epsilon));
    printf("Уравнение: %.8f\n", newton(gammaEquation, gammaEquationD, 0.577, epsilon));


    return NO_ERRORS;
}