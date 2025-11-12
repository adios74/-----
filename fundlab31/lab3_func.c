#include <stdio.h>
#include <string.h>
#include "lab3.h"

errorCode convertToSystem(unsigned int num, unsigned int r) {
    if (r < 1 || r > 5) {
        printf("Степень основания системы счисления должна быть в диапазоне от 1 до 5.\n");
        return INPUT_ERROR;
    }
    char digits[] = "0123456789ABCDEFGHIJKLMNOPQRSTU";
    unsigned int systems[6] = {0, 0b1, 0b11, 0b111, 0b1111, 0b11111};
    unsigned int system = systems[r];
}