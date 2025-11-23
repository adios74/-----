#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>
#include "lab7.h"

errorCode stackInit(Stack *stack, int capacity) {
    stack->data = (char *)malloc(capacity * sizeof(char));
    if (stack->data == NULL) {
        return MEMORY_ERROR;
    }
    stack->capacity = capacity;
    stack->top = -1;
    return NO_ERRORS;
}

errorCode deleteStack(Stack *stack) {
    if (stack->data != NULL) {
        free(stack->data);
        stack->data = NULL;
        return NO_ERRORS;
    }
    return MEMORY_ERROR;
}

int isStackEmpty(Stack *stack) {
    return stack->top == -1;
}

errorCode pushElement(Stack *stack, char c) {
    if (stack->capacity <= (stack->top + 1)) {
        stack->capacity *= 2;
        stack->data = realloc(stack->data, stack->capacity * sizeof(char));
        if (stack->data == NULL) {
            return MEMORY_ERROR;
        }
    }
    stack->top += 1;
    stack->data[stack->top] = c;
    return NO_ERRORS;
}

char popElement(Stack *stack) {
    if (stack->top != -1) {
        char bracket = stack->data[stack->top];
        stack->top -= 1;
        return bracket;
    }
    return ' ';
}

char topElement(Stack *stack) {
    if (stack->top < 0) {
        return 0;
    }
    return stack->data[stack->top];
}

int isDigit(char c) {
    return c <= '9' && c >= '0';
}

int isBigLetter(char c) {
    return c <= 'Z' && c >= 'A';
}

int isSeparator(char c) {
    return c == ' ' || c == '\t' || c == '\v' || c == '\r';
}

int isOpeartor(char c) {
    return c == '*' || c == '/' || c == '+' || c == '-' || c == '^';
}

int precedence(char op) {
    if (op == '~') {
        return 4;
    } else if (op == '^') {
        return 3;
    } else if (op == '*' || op == '/') {
        return 2;
    } else if (op == '+' || op == '-') {
        return 1;
    }
    return 0;
}

errorCode power(int base, int num, long long *out) {
    if (num < 0) {
        printf("Возведение числа в отрицательную степень не поддерживается.\n");
        return INPUT_ERROR;
    }
    int sign = 0;
    if (base < 0) {
        sign = 1;
        base *= -1;
    }
    long long res = 1;
    for (int i = 0; i < num; i++) {
        if (res > LLONG_MAX / base) {
            printf("Переполнение.\n");
            return MEMORY_ERROR;
        }
        res *= base;
    }
    if (sign && (num % 2) != 0) {
        res *= -1;
    }
    *out = res;
    return NO_ERRORS; 
}

errorCode toPostfix(const char *expression, char res[][TOKEN_LEN], int *count) {
    Stack ops;
    if (!stackInit(&ops, 32)) {
        return STACK_ERROR;
    }
    int idx = 0;
    int k = 0;
    int waitForMinus = 0;
    while (expression[idx]) {
        if (isSeparator(expression[idx])) {
            idx++;
            continue;
        } 
        if (isDigit(expression[idx])) {
            int j = 0;
            while (isDigit(expression[idx]) && j < TOKEN_LEN - 1) {
                res[k][j] = expression[idx];
                idx++;
                j++;
            }
            res[k][j] = '\0';
            k++;
            waitForMinus = 0;
            continue;
        }
        if (isBigLetter(expression[idx])) {
            res[k][0] = expression[idx];
            idx++;
            res[k][1] = '\0';
            k++;
            waitForMinus = 0;
            continue;
        }
        if (expression[idx] == '(') {
            pushElement(&ops, '(');
            waitForMinus = 1;
            idx++;
            continue;
        }
        if (expression[idx] == ')') {
            while (!isStackEmpty(&ops) && topElement(&ops) != '(') {
                char c = popElement(&ops);
                res[k][0] = c;
                res[k][1] = '\0';
                k++;
            }
            if (isStackEmpty(&ops)) {
                deleteStack(&ops);
                return INPUT_ERROR;
            }
            popElement(&ops);
            waitForMinus = 0;
            idx++;
            continue;
        }
        if (isOpeartor(expression[idx])) {
            char o = expression[idx];
            if (o == '-' && waitForMinus) {
                o = '~';
            }
            while (!isStackEmpty(&ops)) {
                char c = topElement(&ops);
                if (c == '(') {
                    break;
                }
                if (precedence(c) > precedence(o) || (precedence(c) == precedence(o) && o != '^' && o != '~')) {
                    c = popElement(&ops);
                    res[k][0] = c;
                    res[k][1] = '\0';
                    k++;
                } else {
                    break;
                }
            }
            pushElement(&ops, o);
            waitForMinus = 1;
            idx++;
            continue;
        }
    }
    deleteStack(&ops);
    *count = k;
    return NO_ERRORS;
}

errorCode calculatePostfix(Variables *all_vars, char tokens[][TOKEN_LEN], int count, long long *out) {
    long long res[256];
    int res_idx = 0;
    for (int idx = 0; idx < count; idx++) {
        char *token = tokens[idx];
        if (isDigit(token[0])) {
            long long num = 0;
            for (int j = 0; token[j]; j++) {
                num = num * 10 + (token[j] - '0');
            }
            res[res_idx] = num;
            res_idx++;
            continue;
        }
        if (isBigLetter(token[0]) && token[1] == '\0') {
            int id = token[0] - 'A';
            if (!all_vars->initialized[id]) {
                printf("Переменная не инициализирована.\n");
                return INPUT_ERROR;
            }
            res[res_idx] = all_vars->vars[id];
            res_idx++;
            continue;
        }
        if (token[0] == '~' && token[1] == '\0') {
            if (res_idx < 1) {
                printf("Ошибка выражения.\n");
                return INPUT_ERROR;
            }
            res[res_idx - 1] *= -1;
            continue;
        }
        if (isOpeartor(token[0]) && token[1] == '\0') {
            if (res_idx < 2) {
                printf("Ошибка выражения.\n");
                return INPUT_ERROR;
            }
            long long y = res[res_idx - 1];
            res_idx--;
            long long x = res[res_idx - 1];
            res_idx--; 
            long long inter_res = 0;
            switch (token[0]) {
                case '+': {
                    inter_res = x + y;
                    break;
                }
                case '-': {
                    inter_res = x - y;
                    break;
                }
                case '/': {
                    if (y == 0) {
                        printf("Деление на ноль.\n");
                        return INPUT_ERROR;
                    }
                    inter_res = x / y;
                    break;
                }
                case '*': {
                    inter_res = x * y;
                    break;
                }
                case '^': {
                    if (power((int)x, (int)y, &inter_res) != NO_ERRORS) {
                        return INPUT_ERROR;
                    }
                    break;
                }
            }
            res[res_idx] = inter_res;
            continue;
        } else {
            return INPUT_ERROR;
        }
    }
    if (res_idx != 1) {
        return INPUT_ERROR;
    }
    *out = res[0];
    return NO_ERRORS;
}

errorCode write(Variables *all_vars, int line_num, const char *text, const char *type) {
    FILE *file = fopen("lab7.txt", "a");
    if (file == NULL) {
        printf("Ошибка открытия файла.\n");
        return FILE_ERROR;
    }
    fprintf(file, "[%d] %s |", line_num, text);
    int first_var = 1;
    for (int i = 0; i < 26; i++) {
        if (all_vars->initialized[i]) {
            if (!first_var) {
                fprintf(file, ", ");
            }
            fprintf(file, "%c=%lld", 'A' + i, all_vars->vars[i]);
            first_var = 0;
        }
    }
    fprintf(file, " | %s\n", type);
    fclose(file);
    return NO_ERRORS;
}