#include <stdio.h> 
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <limits.h>
#include <float.h>
#include "lab4.h"


errorCode convert(const char* num, double *answer) {
    if (num == NULL || answer == NULL) {
        return CONVERTION_ERROR;
    }
    char *end;
    double x = strtod(num, &end);
    if (*end != '\0' || x == HUGE_VAL || x == -HUGE_VAL) {
        return CONVERTION_ERROR;
    }
    *answer = x;
    return NO_ERRORS;
}

double newton(double (*function)(double), double (*derivative)(double), double initial, double epsilon) {
    double curr_x = initial;
    double prev_x;
    int i = 0;
    do {
        prev_x = curr_x;
        double func_val = function(curr_x);
        double d_val = derivative(curr_x);
        if (fabs(d_val) < epsilon) {
            break;
        }
        curr_x = curr_x - func_val / d_val;
        i++;
    } while (fabs(curr_x - prev_x) > epsilon && i < 10000000);

    return curr_x;
}

double eLimit(double epsilon) {
    double curr_n = 1.0;
    double curr_res = pow(1.0 + 1.0 / curr_n, curr_n);
    double prev_res;
    do {
        prev_res = curr_res;
        curr_n *= 2.0;
        curr_res = pow(1.0 + 1.0 / curr_n, curr_n);
    } while (fabs(curr_res - prev_res) > epsilon && curr_n < 1e15);
    
    return curr_res;
}

double eSeries(double epsilon) {
    double summ = 1.0;
    double curr_term = 1.0;
    int count = 1;
    while (fabs(curr_term) > epsilon && count < 10000000) {
        curr_term /= count;
        summ += curr_term;
        count++;
    }
    return summ;
}

double eEquation(double x) { 
    return log(x) - 1.0;
}

double eEquationD(double x) { 
    return 1.0 / x;
}

double piLimit(double epsilon) {
    double a = sqrt(2 - sqrt(3));
    int n = 12;
    double p = n * a;
    double prev_p = 0;
    int i = 0;
    while (fabs(p - prev_p) > epsilon && i < 100) {
        prev_p = p;
        a = sqrt(2 - sqrt(4 - a * a));
        n *= 2;
        p = n * a;
        i++;
    }
    
    return p / 2.0;
}

double piSeries(double epsilon) {
    double summ = 3.0;
    int n = 1;
    double term;
    do {
        term = 4.0 / ((2.0 * n) * (2.0 * n+1) * (2.0 * n + 2));
        if (n % 2 == 0) term = -term;
        summ += term;
        n++;
    } while (fabs(term) > epsilon && n < 10000000);
    
    return summ;
}

double piEquation(double x) {
    return cos(x) + 1.0;
}

double piEquationD(double x) { 
    return -sin(x);
}

double lnLimit(double epsilon) {
    double n = 1.0;
    double res = n * (pow(2.0, 1.0 / n) - 1.0);
    double prev_res;
    do {
        prev_res = res;
        n *= 2.0;
        res = n * (pow(2.0, 1.0 / n) - 1.0);
    } while (fabs(res - prev_res) > epsilon && n < 1e12);
    
    return res;
}

double lnSeries(double epsilon) {
    double sum = 0.0;
    int n = 1;
    double term;
    do {
        term = 1.0 / (n * pow(2.0, n));
        sum += term;
        n++;
    } while (fabs(term) > epsilon && n < 10000000);
    
    return sum;
}

double lnEquation(double x) { 
    return exp(x) - 2.0;
}

double lnEquationD(double x) { 
    return exp(x);
}

double sqrtLimit(double epsilon) {
    double x = 1.5;
    double prev_x;
    int i = 0;
    do {
        prev_x = x;
        x = (x + 2.0 / x) / 2.0;
        i++;
    } while (fabs(x - prev_x) > epsilon && i < 10000000);
    
    return x;
}

double sqrtProduct(double epsilon) {
    double p = 1.0;
    int k = 2;
    double prev_p;
    do {
        prev_p = p;
        p *= pow(2.0, pow(2.0, -k));
        k++;
    } while (fabs(p - prev_p) > epsilon && k < 1000);
    
    return p;
}

double sqrtEquation(double x) { 
    return x * x - 2.0;
}

double sqrtEquationD(double x) { 
    return 2.0 * x;
}

double gammaLimit(double epsilon) {
    double h_n = 1.0;
    double res = h_n - log(1.0);
    double prev_res;
    int n = 2;
    do {
        prev_res = res;
        h_n += 1.0 / n;
        res = h_n - log(n) - 1.0 / (2.0 * n) + 1.0 / (12.0 * n * n);
        n++;
    } while (fabs(res - prev_res) > epsilon && n < 10000000);
    
    return res;
}

double gammaSeries(double epsilon) {
    (void)epsilon;
    double summ = 0.0;
    int k = 1;
    double term;
    int i = 0;
    do {
        term = 1.0 / k - log(1.0 + 1.0 / k);
        summ += term;
        k++;
        i++;
    } while (i < 5000000);
    
    return summ;
}

double gammaEquation(double x) {
    double n = 1000000.0;
    double h_n = 0.0;
    for (int i = 1; i <= n; i++) {
        h_n += 1.0 / i;
    }
    
    return (h_n - log(n) - 1.0 / (2.0 * n)) - x;
}

double gammaEquationD(double x) {
    (void)x;
    return -1.0;
}

errorCode rightEpsilon(double epsilon) {
    if (epsilon <= 0) {
        return INPUT_ERROR;
    } else if (epsilon < 1e-9) {
        return INPUT_ERROR;
    }
    else if (epsilon > 0.1) {
        return INPUT_ERROR;
    }
    return NO_ERRORS;
}