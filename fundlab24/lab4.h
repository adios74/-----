#ifndef LAB4_H
#define LAB4_H
#include <stdio.h>
#include <stdarg.h>


typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = -1,
    MEMORY_ERROR = -2,
    CONVERTION_ERROR = -3
}errorCode;

int isRoman(char c);
errorCode parseRoman(const char *str, int *result);
errorCode parseZeckendorf(const char *str, unsigned int *result);
errorCode parseBaseNumber(const char *str, int *result, int system, int upper);
int parseSpecifiers(const char *str, FILE *file, const char *format, va_list args);
int overfscanf(FILE *file, const char *format, ...);
int oversscanf(const char *str, const char *format, ...);

#endif