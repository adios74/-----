#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include "lab1.h"
#include <limits.h>

int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("Неправильное количество аргументов.\n");
        return INPUT_ERROR;
    }
    if (strcmp(argv[2], "-f") == 0 || strcmp(argv[2], "/f") == 0)  {
        long x;
        if (convert(argv[1], &x) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        if (x < 0) {
            printf("Число не может быть отрицательным.\n");
            return INPUT_ERROR;
        }
        unsigned long long factorial = 1;
        for (int i = 1; i <= x; i++) {
            if (factorial > ULLONG_MAX / i) {
                printf("Введено слишком большое число.\n");
                return INPUT_ERROR;
            }
            factorial *= i;
        }
        printf("Факториал: %llu\n", factorial);
    } else if (strcmp(argv[2], "-e") == 0 || strcmp(argv[2], "/e") == 0) {
        long x;
        if (convert(argv[1], &x) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        if (x <= 0 || x > 10) {
            printf("Число должно быть в диапазоне от 1 до 10.\n");
            return INPUT_ERROR;
        } 
        printf("Таблица степеней:\n");
        for (int i = 1; i <= 10; i++) {
            for (int j = 1; j <= x; j++) {
                unsigned long long answer = power(i, j);
                if (answer == INPUT_ERROR) {
                    return INPUT_ERROR;
                }
                printf("%llu ", answer);
            }
        printf("\n");
        }
    } else if (strcmp(argv[2], "-a") == 0 || strcmp(argv[2], "/a") == 0) {
        long x;
        if (convert(argv[1], &x) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        if (x < 1) {
            printf("Число должно быть натуральным.\n");
            return INPUT_ERROR;
        }
        long answer = summa(x);
        if (answer == INPUT_ERROR) {
            return INPUT_ERROR;
        }
        printf("Сумма: %ld\n", answer);
    } else if (strcmp(argv[2], "-p") == 0 || strcmp(argv[2], "/p") == 0) {
        long x;
        if (convert(argv[1], &x) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        if (x <= 0) {
            printf("Необходимо ввести натуральное число.\n");
            return INPUT_ERROR;
        }
        if (x == 1) {
            printf("Число не является простым и не является составным.\n");
            return NO_ERRORS;
        }
        if (!simple(x)) {
            printf("Число является составным.\n");
        } else {
            printf("Число является простым.\n");
        }
    } else if (strcmp(argv[2], "-h") == 0 || strcmp(argv[2], "/h") == 0) {
        long x;
        if (convert(argv[1], &x) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        if (x > 100 || x == 0) {
            printf("Нет кратных чисел.\n");
            return NO_ERRORS;
        }
        int numbers = 0;
        if (x < 0) {
            x *= (-1);
        }
        for (int i = 1; i <= 100; i++) {
            if (i % x == 0) {
                printf("%d ", i);
                numbers = 1;
            }
        } 
        if (!numbers) {
            printf("Нет кратных чисел.");
        }
        printf("\n");
    } else if (strcmp(argv[2], "-s") == 0 || strcmp(argv[2], "/s") == 0) {
        long x;
        if (convert(argv[1], &x) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            return CONVERTION_ERROR;
        }
        int len;
        char* result = malloc(sizeof(char) * strlen(argv[1]));
        if (!result) {
            printf("Ошибка выделения памяти.\n");
            return MEMORY_ERROR;
        }
        if (hexadecimal(x, result, &len) != NO_ERRORS) {
            printf("Ошибка перевода числа в другую систему счисления.\n");
            return CONVERTION_ERROR;
        }
        printf("Результат:\n");
        for (int i = len - 1; i >= 0; i--) {
            printf("%c ", result[i]);
        } printf("\n");
        free(result);
    } else {
        printf("Неправильный ввод.\n");
    }
    return NO_ERRORS;
}
