#ifndef LAB5_H
#define LAB5_H
#include <stdio.h>

typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = 1,
    MEMORY_ERROR = 2,
    CONVERTION_ERROR = 3, 
    FILE_ERROR = 4
}conditionCode;

typedef conditionCode(*operation)(int, int, int*); 

int isNum(const char c);
int isLetter(const char c);
conditionCode arabNum(FILE* file1, FILE* file2);
conditionCode latinLet(FILE* file1, FILE* file2);
conditionCode notAlNum(FILE* file1, FILE* file2);
conditionCode hexadecimal(int x, char result[], int *len);
conditionCode toAsc(FILE* file1, FILE* file2);

#endif