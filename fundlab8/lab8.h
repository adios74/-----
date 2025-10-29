#ifndef LAB8_H
#define LAB8_H

#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <stdlib.h>
#include <math.h>

typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = 1,
    MEMORY_ERROR = 2,
    CONVERTION_ERROR = 3
} conditionCode;


typedef conditionCode(*operation)(int, int, int*); 
conditionCode convertToSS(long x, char result[], int *len, long system);
int correctSymb(const char c);
int correctStr(const char buff[]);
conditionCode convert(const char* num, long *answer, long system);
conditionCode compareNums(const long numbuff[], long *maxval, const int length);
conditionCode convertToAns(const long maxval, const long system);


#endif