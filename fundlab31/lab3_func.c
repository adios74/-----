#include <stdio.h>
#include <string.h>
#include "lab3.h"

errorCode convertToSystem(unsigned int num, unsigned int r) {
    if (r < 1 || r > 5) {
        printf("Степень основания системы счисления должна быть в диапазоне от 1 до 5.\n");
        return INPUT_ERROR;
    }
    char digits[] = "0123456789ABCDEFGHIJKLMNOPQRSTU";
    unsigned int systems[6] = {0x0, 0x1, 0x3, 0x7, 0xF, 0x1F};
    unsigned int system = systems[r];
    char answer[BUFSIZ];
    unsigned int idx = 0;
    while (num != 0) {
        unsigned int remainder;
        remainder = num & system;
        answer[idx] = digits[remainder];
        idx++;
        num = num >> r;
    }
    if (idx == 0) {
        printf("0\n");
        return NO_ERRORS;
    }
    while (idx != 0) {
        idx--;
        printf("%c", answer[idx]);
    }
    printf("\n");
    return NO_ERRORS;
}