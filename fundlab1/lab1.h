#ifndef LAB1_H
#define LAB1_H
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = -1,
    MEMORY_ERROR = 2,
    CONVERTION_ERROR = 3
}conditionCode;

typedef conditionCode(*operation)(int, int, int*); 

conditionCode convert(const char* num, long *answer);
unsigned long long power(const int x, const int y);
int simple(const unsigned long long x);
long summa(long x);
conditionCode hexadecimal(long x, char result[], int *len);

#endif
