#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include "lab7.h"

int isSeparator(const char c) {
    if (c == '\t' || c == ' ' || c == '\n') {
        return 1;
    }
    return 0;
}

conditionCode systemIdf(const char buff[], int *system) {
    char max = buff[0];
    for (int i = 0; buff[i] != 0; i++) {
        if (buff[i] > max) {
            max = buff[i];
        } 
    }
    if (max >= 'A' && max <= 'Z') {
        *system = 10 + (max - 'A') + 1;
    } else if (max >= '0' && max <= '9') {
        *system = max - '0' + 1;
    } else if (max >= 'a' && max <= 'z') {
        *system = 10 + (max - 'a') + 1;
    } else {
        printf("Недопустимые символы!\n");
        return SYMBOL_ERROR;
    }
    if (*system == 1) {
        *system = 2;
    }
    
    return NO_ERRORS;
}

conditionCode convert(const char* num, long *answer, int system) {
    if (num == NULL || answer == NULL) {
        return INPUT_ERROR;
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