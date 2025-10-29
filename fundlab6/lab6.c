#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "lab6.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Неверное количество аргументов.\n");
        return INPUT_ERROR;
    }
    double epsilon;
    if (convertToD(argv[1], &epsilon) != NO_ERRORS) {
        printf("Ошибка перевода строки в число.\n");
        return CONVERTION_ERROR;
    }
    if (epsilon <= 0) {
        printf("Некорректное значение epsilon.\n");
        return INPUT_ERROR;
    }

    printf("Ответ:\n");
    double answer1 = trapezia('a', epsilon, 0.0, 1.0);
    printf("a) %f\n", answer1);
    double answer2 = trapezia('b', epsilon, 0.0, 1.0);
    printf("b) %f\n", answer2);
    double answer3 = trapezia('c', epsilon, 0.0, 1.0);
    printf("c) %f\n", answer3);
    double answer4 = trapezia('d', epsilon, 0.0, 1.0);
    printf("d) %f\n", answer4);
    return 0;
}