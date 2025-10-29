#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>
#include <limits.h>
#include "lab1.h"


int nod(const int a, const int b) {
    if (a == 0 || b == 0) {
        return a + b;
    }
    int min_num;
    if (a > b) {
        min_num = b;
    } else {
        min_num = a;
    }
    int del = 0;
    for (int i = 1; i <= min_num; i++) {
        if ((a % i == 0) && (b % i == 0)) {
            del = i;
        }
    }
    return del;
}

int getNumLen(const double num) {
    char str[BUFSIZ];
    sprintf(str, "%f", num);

    char *dot = strchr(str, '.');
    if (dot == NULL) {
        return 0;
    }
    
    char *afterdot = dot + 1;
    int length = strlen(afterdot);
    while (length > 0 && afterdot[length - 1] == '0') {
        length--;
    }
    return length;
}

int power(const int x, const int y) {
    if (y == 0) {
        return 1;
    } 
    if (x == 0) {
        return 0;
    }
    int answer = 1;
    for (int i = 1; i <= y; i++) {
        if (answer > INT_MAX / x) {
            return MEMORY_ERROR;
        }
        answer *= x;
    } 
    return answer;
}

int reduceFrac(const double fraction) {
    int length = getNumLen(fraction);
    if (power(10, length) == INPUT_ERROR) {
        printf("Ошибка возведения числа в степень.\n");
        return MEMORY_ERROR;
    }
    int numerator = (int)round(fraction * power(10, length));
    int denominator = power(10, length);

    int divisor = nod(numerator, denominator);
    if (divisor != 0) {
        denominator /= divisor;
    }
    return denominator;
}

errorCode primeFactorize(const int denominator, int primes[], int *count) {
    int idx = 0;
    int number = denominator;
    while (number % 2 == 0) {
        primes[idx] = 2;
        idx++;
        number /= 2;
    }
    for (int i = 3; i * i <= number; i += 2) {
        while (number % i == 0) {
            primes[idx] = i;
            idx++;
            number /= i;
        }
    }
    if (number > 1) {
        primes[idx] = number;
        idx++;
    }
    *count = idx;
    return NO_ERRORS;
}

errorCode determFrac(const int system, int count, ...) {
    if (system < 2 || system > 36) {
        printf("Некорректное значение системы счисления.\n");
        return INPUT_ERROR;
    }
    va_list fractions;
    va_start(fractions, count);

    for (int i = 0; i < count; i++) {
        double frac = va_arg(fractions, double);
        if (frac >= 1.0 || frac <= 0.0) {
            printf("Некорректное значение дроби.\n");
            return INPUT_ERROR;
        }
        int denominator = reduceFrac(frac);

        int primesNum[BUFSIZ];
        int primesCount1;
        primeFactorize(denominator, primesNum, &primesCount1);

        int primesSystem[BUFSIZ];
        int primesCount2;
        primeFactorize(system, primesSystem, &primesCount2);

        int ok = 1;
        for (int k = 0; k < primesCount1; k++) {
            int found = 0;
            for (int m = 0; m < primesCount2; m++) {
                if (primesNum[k] == primesSystem[m]) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                ok = 0;
                break;
            }
        }
        if (!ok) {
            printf("%f Не имеет конечного представления в системе счисления с основанием %d.\n", frac, system);
        } else {
            printf("%f Имеет конечное представление в системе счисления с основанием %d.\n", frac, system);
        }
        ok = 0;
    }
    va_end(fractions);
    return NO_ERRORS;
}