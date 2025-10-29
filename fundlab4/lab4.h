#ifndef LAB4_H
#define LAB4_H
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>


typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = -1,
    MEMORY_ERROR = 2,
    CONVERTION_ERROR = 3
}errorCode;


errorCode convert(const char* num, double *answer);
double newton(double (*function)(double), double (*derivative)(double), double initial, double epsilon);
double eLimit(double epsilon);
double eSeries(double epsilon);
double eEquation(double x);
double eEquationD(double x);
double piLimit(double epsilon);
double piSeries(double epsilon);
double piEquation(double x);
double piEquationD(double x);
double lnLimit(double epsilon);
double lnSeries(double epsilon);
double lnEquation(double x);
double lnEquationD(double x);
double sqrtLimit(double epsilon);
double sqrtProduct(double epsilon);
double sqrtEquation(double x);
double sqrtEquationD(double x);
double gammaLimit(double epsilon);
double gammaSeries(double epsilon);
double gammaEquation(double x);
double gammaEquationD(double x);
errorCode rightEpsilon(double epsilon);

#endif