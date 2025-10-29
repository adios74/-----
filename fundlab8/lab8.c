#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <stdlib.h>
#include <math.h>
#include "lab8.h"


int main() {
    long system;
    char systembuff[BUFSIZ];
    char* systemptr = systembuff;
    int c;
    int l = 0;
    while ((c = getchar()) != '\n' && c != EOF) {
        if (c <= '9' && c >= '0') {
            l++;
            if (l > 2) {
                printf("Неправильное значение системы счисления.\n");
                return INPUT_ERROR;
            }
            *systemptr++ = c;
        } else {
            printf("Неправильное значение системы счисления.\n");
            return INPUT_ERROR;
        }
    }
    *systemptr = 0;
    char *end;
    system = strtol(systembuff, &end, 10);
    if (end == systembuff || *end != '\0') {
        printf("Неправильное значение системы счисления.\n");
        return INPUT_ERROR;
    }
    if (system > 36 || system < 2) {
        printf("Неправильное значение системы счисления.\n");
        return INPUT_ERROR;
    }
    printf("Система счисления: %ld\n", system);
    char buff[BUFSIZ];
    char *strptr = buff;
    long numbuff[BUFSIZ];
    long *numptr = numbuff;
    int count = 0;
    int ch;
    int flag = 0;
    int sign = 1;
    while (1) {
        ch = getchar();
        if (ch == '-' && !flag) {
            sign = -1;
            continue;
        }
        if (ch == '\n') {
            *strptr = 0;
            if (strcmp(buff, "Stop") == 0) {
                break;
            }
            if (strcmp(buff, " ") == 0 || strcmp(buff, "") == 0 || strcmp(buff, "\t") == 0) {
                printf("Была введена пустая строка.\n");
                return INPUT_ERROR;
            }
            if (!correctStr(buff)) {
                return INPUT_ERROR;
            }
            long answer;
            long *ansptr = &answer;
            if (convert(buff, ansptr, system) == INPUT_ERROR) {
                return INPUT_ERROR;
            }
            answer *= sign;
            if (count < BUFSIZ) {
                *numptr++ = answer;
                count++;
            } else {
                printf("Переполнение буфера чисел.\n");
                return MEMORY_ERROR;
            }
            strptr = buff;
            *buff = 0;
            flag = 0;
            continue;
        }
        if (strptr < buff + BUFSIZ - 1) {
            *strptr++ = (char)ch;
        } else {
            printf("Переполнение буфера ввода.\n");
            return MEMORY_ERROR;
        }
        flag = 1;
    }
    if (count > 0) {
        long maxval;
        compareNums(numbuff, &maxval, count);
        if (convertToAns(maxval, system) != NO_ERRORS) {
            printf("Ошибка перевода числа в другую систему счисления.\n");
            return CONVERTION_ERROR;
        } 
        printf(" ");
        if (convertToAns(maxval, 9) != NO_ERRORS) {
            printf("Ошибка перевода числа в другую систему счисления.\n");
            return CONVERTION_ERROR;
        }
        printf(" ");
        if (convertToAns(maxval, 18) != NO_ERRORS) {
            printf("Ошибка перевода числа в другую систему счисления.\n");
            return CONVERTION_ERROR;
        }
        printf(" ");
        if (convertToAns(maxval, 27) != NO_ERRORS) {
            printf("Ошибка перевода числа в другую систему счисления.\n");
            return CONVERTION_ERROR;
        }
        printf(" ");
        if (convertToAns(maxval, 36) != NO_ERRORS) {
            printf("Ошибка перевода числа в другую систему счисления.\n");
            return CONVERTION_ERROR;
        }
        printf("\n");
    }

    return 0;
}