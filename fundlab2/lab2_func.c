#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "lab2.h"

conditionCode convert(const char* num, int *answer) {
    if (num == NULL || answer == NULL) {
        return CONVERTION_ERROR;
    }
    char *end;
    long x = strtol(num, &end, 10);
    if (*end != '\0') {
        return CONVERTION_ERROR;
    }
    if (x >= INT_MAX || x <= INT_MIN) {
        return CONVERTION_ERROR;
    }
    *answer = (int)x;
    return NO_ERRORS;
}

int isNumber(const char ch) {
    if (ch <= '9' && ch >= '0') {
        return 1;
    }
    return 0;
}

int maximum(const int n[], const int s) {
    int max = n[0];
    for (int i = 0; i < s; i++) {
        if (n[i] > max) {
            max = n[i];
        }
        if (n[i] <= 0) {
            return 0;
        } 
    }
    return max;
}

int simple(const int x) {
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

conditionCode simpleNumbers(const int s, int snum[]) {
    int idx = 0;
    for (int i = 2; idx < s; i++) {
        if (simple(i)) {
            snum[idx] = i;
            idx++;
        }
    }
    return NO_ERRORS;
}