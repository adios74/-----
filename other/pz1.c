#include <stdio.h>

typedef enum {
    OK = 0,
    WRONG_INPUT = 1,
} errorCodes;

typedef errorCodes(*operation)(int, int, int*); 

errorCodes parseInt(char* str, int* a) {
    if (str[1] != 0) {
        return WRONG_INPUT;
    }
    if (a == NULL) {
        return WRONG_INPUT;
    }
    *a = 0;
    int i = 0;
    signed char negative = 1;
    while (str[i] != 0) {
        if (str[i] == '-' && i == 0) {
            negative = -1;
        } else if (str[i] >= '0' && str[i] <= '9') {
            *a *= 10;
            *a += str[i] - '0';
        } else {
            return WRONG_INPUT;
        }
        i++;
    }
    *a *= negative;
    return OK;
}

errorCodes parseOperations(char* str, int* opPos) {
    if (str[1] != 0) {
        return WRONG_INPUT;
    }
    if (opPos == NULL) {
        return WRONG_INPUT;
    }
    switch (str[0]) {
        case '+': {
            *opPos = 0;
            break;
        } 
        case '-': {
            *opPos = 1;
            break;
        }
        case '*': {
            *opPos = 2;
            break;
        }
        case '/': {
            *opPos = 3;
            break;
        }
        default: {
            return -1;
        }
    }
    return OK;
}

errorCodes add(int a, int b, int* res) {
    if (res == NULL) {
        return WRONG_INPUT;
    }
    *res = a + b;
    return OK;
}

errorCodes sub(int a, int b, int* res) {
    if (res == NULL) {
        return WRONG_INPUT;
    }
    *res = a - b;
    return OK;
}

errorCodes mul(int a, int b, int* res) {
    if (res == NULL) {
        return WRONG_INPUT;
    }
    *res = a * b;
    return OK;
}

errorCodes div(int a, int b, int* res) {
    if (res == NULL) {
        return WRONG_INPUT;
    }
    if (b == 0) {
        return WRONG_INPUT;
    }
    *res = a / b;
    return OK;
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        printf("Недостаточно аргументов.\n");
        return WRONG_INPUT;
    }
    int a = 0;
    int b = 0;
    int c = 0;
    if (parseInt(argv[1], &a) != OK) {
        return -2;
    }
    if (parseInt(argv[2], &a) != OK) {
        return -3;
    }
    if (parseOperations(argv[3], &a) != OK) {
        return -4;
    }
    operation ops[] = {&add, &sub, &mul, &div};
    operation op = ops[c];
    int result = 0;
    if (op(a, b, &result) != OK) {
        return -5;
    }
    printf("%d %s %d = %d\n", a, argv[2], b, result);
    return 0;
}