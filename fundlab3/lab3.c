#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include "lab3.h"

int main(int argc, char *argv[]) {
    
    if (argc < 2) {
        printf("Неправильный ввод.\n");
        return INPUT_ERROR;
    } 
    if (strcmp(argv[1], "-q") == 0 || strcmp(argv[1], "/q") == 0) {
        if (argc != 6) {
            printf("Неправильное количество аргументов.\n");
            return INPUT_ERROR;
        }
        double epsilon;
        if (convertToD(argv[2], &epsilon) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        if (epsilon == 0.0 || epsilon < 0.0) {
            printf("Неправильное значение epsilon.\n");
            return INPUT_ERROR;
        }
        double a;
        if (convertToD(argv[3], &a) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        double b;
        if (convertToD(argv[4], &b) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        double c;
        if (convertToD(argv[5], &c) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        if (permutations(epsilon, a, b, c) != NO_ERRORS) {
            printf("Ошибка при решении уравнений.\n");
            return SOLVING_ERROR;
        }
    } else if (strcmp(argv[1], "-m") == 0 || strcmp(argv[1], "/m") == 0) {
        if (argc != 4) {
            printf("Неправильное количество аргументов.\n");
            return INPUT_ERROR;
        }
        long x;
        if (convertToL(argv[2], &x) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        long y;
        if (convertToL(argv[3], &y) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        if (x == 0 || y == 0) {
            printf("Нужно ввести два ненулевых целых числа.\n");
            return INPUT_ERROR;
        }
        if (x % y == 0) {
            printf("Кратно.\n");
        } else {
            printf("Некратно.\n");
        }
    } else if (strcmp(argv[1], "-t") == 0 || strcmp(argv[1], "/t") == 0) {
        if (argc != 6) {
            printf("Неправильное количество аргументов.\n");
            return INPUT_ERROR;
        }
        double epsilon;
        if (convertToD(argv[2], &epsilon) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        if (epsilon == 0.0 || epsilon < 0.0) {
            printf("Неправильное значение epsilon.\n");
            return INPUT_ERROR;
        }
        double x; 
        if (convertToD(argv[3], &x) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        double y;
        if (convertToD(argv[4], &y) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        double z;
        if (convertToD(argv[5], &z) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        if (x <= epsilon || y <= epsilon || z <= epsilon) {
            printf("Не могут являться длинами сторон треугольника.\n");
            return 1;
        }
        if (pifagor(epsilon, x, y, z) || pifagor(epsilon, x, z, y) || pifagor(epsilon, y, z, x)) {
            printf("Могут являться длинами сторон прямоугольного треугольника.\n");
        } else {
            printf("Не могут являться длинами сторон прямоугольного треугольника.\n");
        }
    } else {
        printf("Неправильный ввод.\n");
        return INPUT_ERROR;
    }
    return 0;
}