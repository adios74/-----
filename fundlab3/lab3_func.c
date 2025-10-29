#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <limits.h>
#include <float.h>
#include "lab3.h"


conditionCode convertToD(const char* num, double *answer) {
    if (num == NULL || answer == NULL) {
        return CONVERTION_ERROR;
    }
    char *end;
    long double x = strtod(num, &end);
    if (*end != '\0') {
        return CONVERTION_ERROR;
    }
    if (x >= DBL_MAX || x <= -DBL_MAX) {
        return CONVERTION_ERROR;
    }
    *answer = (double)x;
    return NO_ERRORS;
}

conditionCode convertToL(const char* num, long *answer) {
    if (num == NULL || answer == NULL) {
        return CONVERTION_ERROR;
    }
    char *end;
    long long x = strtol(num, &end, 10);
    if (*end != '\0') {
        return CONVERTION_ERROR;
    }
    if (x >= LONG_MAX || x <= LONG_MIN) {
        return CONVERTION_ERROR;
    }
    *answer = (long)x;
    return NO_ERRORS;
}

conditionCode solving(const double epsilon, const double a, const double b, const double c) {
    if (fabs(a) <= epsilon && fabs(b) > epsilon && fabs(c) > epsilon) {
        double answer;
        answer = ((-1) * c) / b;
        printf("Решения:\n");
        if (fabs(answer) < epsilon) {
            printf("%f\n", 0.0);
        } else {
            printf("%f\n", answer);
        }
    } else if (fabs(a) <= epsilon && fabs(b) <= epsilon && fabs(c) > epsilon) {
        printf("Нет решений.\n");
    } else if (fabs(a) <= epsilon && fabs(b) <= epsilon && fabs(c) <= epsilon) {
        printf("Бесконечно много решений уравнения.\n");
    } else if (fabs(a) <= epsilon && fabs(b) > epsilon && fabs(c) <= epsilon) {
        printf("Решения:\n");
        printf("%f\n", 0.0);
    } else if (fabs(a) > epsilon && fabs(b) <= epsilon && fabs(c) <= epsilon){
        printf("Решения:\n");
        printf("%f\n", 0.0);
    } else {
        double d = pow(b, 2) - 4 * a * c;
        if (fabs(d) <= epsilon) {
            double answer;
            answer = ((-1) * b) / (2 * a);
            if (fabs(answer) < epsilon) {
                printf("Решения:\n");
                printf("%f\n", 0.0);
            } else {
                printf("Решения:\n");
                printf("%f\n", answer);
            }
        } else if (d < 0) {           
            printf("Нет решений.\n");
        } else if (d > 0) {
            double answer1, answer2;
            printf("Решения:\n");
            answer1 = ((-1) * b - sqrt(d)) / (2 * a);
            answer2 = ((-1) * b + sqrt(d)) / (2 * a);
            if (fabs(answer1) < epsilon) {
                printf("%f\n", 0.0);
            } else {
                printf("%f\n", answer1);
            }
            if (fabs(answer1) < epsilon) {
                printf("%f\n", 0.0);
            } else {
                printf("%f\n", answer2);
            }
        }
    }
    return NO_ERRORS;
}

int pifagor(const double epsilon, const double a, const double b, const double c) {
    if (fabs(a * a + b * b - c * c) < epsilon) {
        return 1;
    }
    return 0;
}

conditionCode printAns(const double epsilon, const double a, const double b, const double c) {
    printf("a = %f b = %f c = %f \n", a, b, c);
    solving(epsilon, a, b, c);
    return NO_ERRORS;
}

// вынести в функцию решение
conditionCode permutations(const double epsilon, const double a, const double b, const double c) {
    printAns(epsilon, a, b, c);
    if (a == b && a != c) {
        printAns(epsilon, a, c, b);
        printAns(epsilon, c, a, b);
    } else if (a == c && a != b) {
        printAns(epsilon, a, c, b);
        printAns(epsilon, b, a, c);
    } else if (b == c && b != a) {
        printAns(epsilon, b, a, c);
        printAns(epsilon, b, c, a);
    } else if (a != b && a != c && b != c) {
        printAns(epsilon, a, c, b);
        printAns(epsilon, b, a, c);
        printAns(epsilon, b, c, a);
        printAns(epsilon, c, a, b);
        printAns(epsilon, c, b, a);
    }
    return NO_ERRORS;
}