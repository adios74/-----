#ifndef LAB7_H
#define LAB7_H
#include <limits.h>
#include <stdio.h>
#include <ctype.h>

typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = 1,
    MEMORY_ERROR = 2,
    FILE_ERROR = 3,
    SYMBOL_ERROR = 4
} conditionCode;

typedef conditionCode(*operation)(int, int, int*); 

conditionCode systemIdf(const char buff[], int* system);
int isSeparator(const char c);
conditionCode convert(const char* num, long *answer, int system);

#endif
