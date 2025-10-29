#ifndef LAB3_H
#define LAB3_H

typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = 1,
    MEMORY_ERROR = 2,
    CONVERTION_ERROR = 3, 
    SOLVING_ERROR = 4
}conditionCode;

typedef conditionCode(*operation)(int, int, int*); 

conditionCode convertToD(const char* num, double *answer);
conditionCode convertToL(const char* num, long *answer);
conditionCode solving(const double epsilon, const double a, const double b, const double c);
int pifagor(const double epsilon, const double a, const double b, const double c);
conditionCode permutations(const double epsilon, const double a, const double b, const double c);
conditionCode printAns(const double epsilon, const double a, const double b, const double c);

#endif