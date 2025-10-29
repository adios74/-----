#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <stdlib.h>
#include <math.h>
#include "lab8.h"


conditionCode convertToSS(long x, char result[], int *len, long system) {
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
        a = x % system;
        if (a < 10) {
            result[idx] = (char) ('0' + a);
            idx++;
        } else {
            result[idx] = (char) ('A' + (a - 10));
            idx++;
        }
        x = x / system;
    }
    if (sign) {
        result[idx] = '-';
        idx++;
    }
    *len = idx;
    return NO_ERRORS;
}

int correctSymb(const char c) {
    if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
        return 1;
    }
    return 0;
}

int correctStr(const char buff[]) {
    for (int i = 0; i < strlen(buff); i++) {
        if (!correctSymb(buff[i])) {
            printf("Некорректное значение параметра.\n");
            return 0;
        }
    }
    return 1;
}

conditionCode convert(const char* num, long *answer, long system) {
    if (num == NULL || answer == NULL) {
        return CONVERTION_ERROR;
    }
    char *end;
    long long x = strtol(num, &end, system);
    if (*end != '\0') {
        printf("Некорректное значение параметра.\n");
        return INPUT_ERROR;
    }
    if (x >= LONG_MAX || x <= LONG_MIN) {
        printf("Некорректное значение параметра.\n");
        return INPUT_ERROR;
    }
    *answer = (long)x;
    return NO_ERRORS;
}

conditionCode compareNums(const long numbuff[], long *maxval, const int length) {
    long max = numbuff[0];
    for (int i = 0; i < length; i++) {
        if (labs(numbuff[i]) > labs(max)) {
            max = numbuff[i];
        }
    }
    *maxval = max;
    return NO_ERRORS;
}

conditionCode convertToAns(const long maxval, const long system) {
    int maxlength = sizeof(long) * 8 + 2;
    char* result = malloc(sizeof(char) * maxlength);
    if (!result) {
        printf("Ошибка выделения памяти.\n");
        return CONVERTION_ERROR;
    }
    int length;
    if (convertToSS(maxval, result, &length, system) != NO_ERRORS) {
        printf("Ошибка перевода числа.\n");
        free(result);
        return CONVERTION_ERROR;
    }
    for (int i = length - 1; i >= 0; i--) {
        printf("%c", result[i]);
    } 
    free(result);
    return NO_ERRORS;
}