#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include <float.h>
#include <math.h>
#include "lab6.h"

conditionCode convertToD(const char* num, double *answer) {
    if (num == NULL || answer == NULL) {
        return CONVERTION_ERROR;
    }
    char *end;
    long double x = strtod(num, &end);
    if (*end != '\0') {
        return CONVERTION_ERROR;
    }
    if (x >= DBL_MAX ) {
        return CONVERTION_ERROR;
    }
    *answer = (double)x;
    return NO_ERRORS;
}

double solveFunc(char c, double epsilon, double x) {
    double xfunc;
    if (c == 'a') {
        if (fabs(x) < epsilon) {
            xfunc = 1.0;
        } else {
            xfunc = log(1.0 + x) / x;
        }
    } else if (c == 'b') {
        xfunc = exp(- x * x / 2.0);
    } else if (c == 'c') {
        if (x >= 1.0 - epsilon) {
            xfunc = -log(epsilon);
        } else {
            xfunc = -log(1.0 - x);
        }
    } else if (c == 'd') {
        if (fabs(x) < epsilon) {
            xfunc = 1.0;
        } else {
            xfunc = pow(x, x);
        }
    } else {
        return 0.0;
    }
    return xfunc;
}

double summ(char c, double epsilon, double x, double h, int k) {
    double sum = 0.0;
    for (int i = 1; i < k; i += 2) {
        double z = x + i * h;
        double zfunc = solveFunc(c, epsilon, z);
        sum += zfunc;
    }
    return sum;
}

double trapezia(char c, double epsilon, double x, double y) {
    int k =1;
    double h = y - x;
    double prev = 0.0;
    double xfunc = solveFunc(c, epsilon, x);
    double yfunc = solveFunc(c, epsilon, y);
    double answer = (xfunc + yfunc) * h / 2.0;
    while (fabs(answer - prev) > epsilon) {
        prev = answer;
        k *= 2;
        h = (y - x) / k;
        
        double sum = summ(c, epsilon, x, h, k);
        answer = prev / 2.0 + h * sum;
    }
    
    return answer;
}
