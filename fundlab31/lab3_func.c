#include <stdio.h>
#include <string.h>
#include "lab3.h"

unsigned int increment(unsigned int num) {
    unsigned int a = 1;
    while (a != 0) {
        unsigned int sum = num ^ a;
        a = (num & a) << 1;
        num = sum;
    }
    return num;
}

unsigned int decrement(unsigned int num) {
    unsigned int a = 1;
    while (a != 0) {
        unsigned int difference = num ^ a;
        a = ((~num) & a) << 1;
        num = difference;
    }
    return num;
}

errorCode convertToSystem(int num, unsigned int r) {
    if (r < 1 || r > 5) {
        printf("Степень основания системы счисления должна быть в диапазоне от 1 до 5.\n");
        return INPUT_ERROR;
    }
    int sign = 0;
    if (num < 0) {
        sign = 1;
        num = increment(~num);
    }
    char digits[] = "0123456789ABCDEFGHIJKLMNOPQRSTU";
    unsigned int systems[6] = {0x0, 0x1, 0x3, 0x7, 0xF, 0x1F};
    unsigned int system = systems[r];
    char answer[BUFSIZ];
    unsigned int idx = 0;
    while (num != 0) {
        unsigned int remainder = num & system;
        answer[idx] = digits[remainder];
        idx = increment(idx);
        num = num >> r;
    }
    if (idx == 0) {
        printf("0\n");
        return NO_ERRORS;
    }
    if (sign) {
        printf("-");
    }
    while (idx != 0) {
        idx = decrement(idx);
        printf("%c", answer[idx]);
    }
    printf("\n");
    return NO_ERRORS;
}