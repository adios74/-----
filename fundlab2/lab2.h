#ifndef LAB2_H
#define LAB2_H

typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = 1,
    MEMORY_ERROR = 2,
    CONVERTION_ERROR = 3
}conditionCode;

typedef conditionCode(*operation)(int, int, int*); 

conditionCode convert(const char* num, int *answer);
int isNumber(const char ch);
int maximum(const int n[], const int s);
int simple(const int x);
conditionCode simpleNumbers(const int s, int snum[]);

#endif