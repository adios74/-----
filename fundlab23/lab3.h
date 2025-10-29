#ifndef LAB3_H
#define LAB3_H
#include <stdio.h>
#include <stdarg.h>


typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = -1,
    MEMORY_ERROR = -2,
    CONVERTION_ERROR = -3
}errorCode;

typedef errorCode(*operation)(int, int, int*);

char* toRoman(const int num);
char *convertToSystem(int num, int system, char result[], int upper);
int power(const int x, const int y);
errorCode convertFromSystem(char *num, int system, int upper, int *result);
errorCode numToStr(int num, char* str, int system, int upper);
errorCode memoryDump(char *buf, void *num, size_t size);
errorCode zeckendorfRepresentation(char *buf, unsigned int num);
int specifierParse(char *str, FILE *file, const char *format, va_list args);
int oversprintf(char *str, const char *format, ...);
int overfprintf(FILE *file, const char *format, ...);

#endif