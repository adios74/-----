#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "lab2.h"

int main() {
    char buff[BUFSIZ];
    char* ptr = buff;
    int ch;
    printf("Количество запросов:\n");
    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (isNumber(ch)) {
            *ptr++ = ch;
        } else {
            printf("Количество запросов не является правильным числом.\n");
            return INPUT_ERROR;
        }   
    }
    *ptr = 0;
    if (ptr == buff) {
        printf("Количество запросов не было введено.\n");
        return INPUT_ERROR;
    }
    int t;
    if (convert(buff, &t) != NO_ERRORS) {
        printf("Ошибка перевода строки в число.\n");
        return CONVERTION_ERROR;
    }
    if (t <= 0) {
        printf("Количество запросов должно быть положительным целым числом.\n");
        return INPUT_ERROR;
    }
    if (t > 1000000) {
        printf("Лимит количества запросов: 1000000.\n");
        return INPUT_ERROR;
    }
    int *numbers = malloc(sizeof(int) * t);
    if (!numbers) {
        printf("Ошибка выделения памяти.\n");
        return MEMORY_ERROR;
    }
    printf("Порядковые номера:\n");
    for (int j = 0; j < t; j++) {
        int ch;
        char numbuff[BUFSIZ];
        char *numptr = numbuff;
        while ((ch = getchar()) != '\n' && ch != EOF && ch != ' ') {
            if (isNumber(ch)) {
                *numptr++ = ch;
            } else {
                printf("Порядковый номер должен быть положительным целым числом.\n");
                free(numbers);
                return INPUT_ERROR;
            }
        }
        *numptr = 0;
        if (numptr == numbuff) {
            printf("Порядковый номер должен быть положительным целым числом.\n");
            free(numbers);
            return INPUT_ERROR;
        }
        int x;
        if (convert(numbuff, &x) != NO_ERRORS) {
            printf("Ошибка перевода строки в число.\n");
            free(numbers);
            return CONVERTION_ERROR;
        }
        if (x <= 0) {
            printf("Порядковый номер должен быть положительным целым числом.\n");
            free(numbers);
            return INPUT_ERROR;
        } else if (x > 1000000) {
            printf("Лимит порядкового номера: 1000000\n");
            free(numbers);
            return INPUT_ERROR;
        }
        numbers[j] = x;
    }
    int max = maximum(numbers, t);
    if (!max) {
        printf("Все порядковые номера должны быть положительными целыми числами.\n");
        free(numbers);
        return INPUT_ERROR;
    }
    int *snum = (int*)malloc(max * sizeof(int));
    if (!snum) {
        printf("Ошибка выделения памяти.\n");
        free(numbers);
        return MEMORY_ERROR;
    }
    if (simpleNumbers(max, snum) != NO_ERRORS) {
        printf("Ошибка проверки простых чисел.\n");
        free(numbers);
        free(snum);
        return INPUT_ERROR;
    }
    printf("Простые числа:\n");
    for (int i = 0; i < t; i++) {
        printf("%d\n", snum[numbers[i] - 1]);
    }
    free(snum);
    free(numbers);
    return 0;
}