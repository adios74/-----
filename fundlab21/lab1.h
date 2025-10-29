#ifndef LAB1_H
#define LAB1_H


typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = -1,
    MEMORY_ERROR = -2,
    CONVERTION_ERROR = -3
}errorCode;

typedef errorCode(*operation)(int, int, int*);


int nod(const int a, const int b);
int getNumLen(const double num);
int power(const int x, const int y);
int reduceFrac(const double fraction);
errorCode primeFactorize(const int denominator, int primes[], int *count);
errorCode determFrac(const int system, int count, ...);

#endif