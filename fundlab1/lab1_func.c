#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include "lab1.h"
#include <limits.h>


conditionCode convert(const char* num, long *answer) {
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


unsigned long long power(const int x, const int y) {
    unsigned long long answer = 1;
    for (int i = 1; i <= y; i++) {
        if (answer > ULLONG_MAX / x) {
            printf("Введено слишком большое число.\n");
            return INPUT_ERROR;
        }
        answer *= x;
    } return answer;
}

long summa(long x) {
    long answer = 0;
    for (long i = 0; i <= x; i++) {
        if (answer > LONG_MAX - i) {
            printf("Введено слишком большое число.\n");
            return INPUT_ERROR;
        }
        answer += i;
    }
    return answer;
}

int simple(const unsigned long long x) {
    if (x == 2) {
        return 1;
    } 
    if (x % 2 == 0 || x <= 1) {
        return 0;
    }
    for (int i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            return 0;
        }
    }
    return 1;
}

conditionCode hexadecimal(long x, char result[], int *len) {
    int a;
    int idx = 0;
    int sign = 0; 
    if (x < 0) {
        sign = 1;
        x *= (-1);
    }
    if (x == 0) {
        result[idx] = '0';
        idx++;
        *len = idx;
        return NO_ERRORS;
    }
    while (x != 0) {
        a = x % 16;
        if (a < 10) {
            result[idx] = (char) ('0' + a);
            idx++;
        } else {
            result[idx] = (char) ('A' + (a - 10));
            idx++;
        }
        x = x / 16;
    }
    if (sign) {
        result[idx] = '-';
        idx++;
    }
    *len = idx;
    return NO_ERRORS;
}

