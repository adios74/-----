#ifndef LAB6_H
#define LAB6_H

typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = -1,
    MEMORY_ERROR = 2,
    CONVERTION_ERROR = 3
}conditionCode;

typedef conditionCode(*operation)(int, int, int*); 

conditionCode convertToD(const char* num, double *answer);
double solveFunc(char c, double epsilon, double x);
double summ(char c, double epsilon, double x, double h, int k);
double trapezia(char c, double epsilon, double x, double y);

#endif