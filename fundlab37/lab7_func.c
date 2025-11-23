#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>
#include "lab7.h"

errorCode convert(const char* num, long *answer) {
    if (num == NULL || answer == NULL) {
        return CONVERTION_ERROR;
    }
    char *end;
    long long x = strtol(num, &end, 10);
    if (*end != '\0') {
        return CONVERTION_ERROR;
    }
    if (x >= LONG_MAX || x <= LONG_MIN) {
        return CONVERTION_ERROR;
    }
    *answer = (long)x;
    return NO_ERRORS;
}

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

int isSmallLetter(char c) {
    return c <= 'z' && c >= 'a';
}

int isSeparator(char c) {
    return c == ' ' || c == '\t' || c == '\v' || c == '\r';
}

int isOperator(char c) {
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

errorCode power(int base, int num, long *out) {
    if (num < 0) {
        printf("Возведение числа в отрицательную степень не поддерживается.\n");
        return INPUT_ERROR;
    }
    int sign = 0;
    if (base < 0) {
        sign = 1;
        base *= -1;
    }
    long res = 1;
    for (int i = 0; i < num; i++) {
        if (res > LONG_MAX / base) {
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
    if (stackInit(&ops, 32) != NO_ERRORS) {
        return STACK_ERROR;
    }
    int idx = 0;
    int k = 0;
    int waitForMinus = 1;
    while (expression[idx]) {
        if (isSeparator(expression[idx])) {
            idx++;
            continue;
        } 
        if (isSmallLetter(expression[idx])) {
            deleteStack(&ops);
            return INPUT_ERROR;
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
        if (isOperator(expression[idx])) {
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
    while (!isStackEmpty(&ops)) {
        char c = popElement(&ops);
        if (c == '(') {
            deleteStack(&ops);
            return INPUT_ERROR;
        }
        res[k][0] = c;
        res[k][1] = '\0';
        k++;
    }
    *count = k;
    deleteStack(&ops);
    return NO_ERRORS;
}

errorCode calculatePostfix(Variables *all_vars, char tokens[][TOKEN_LEN], int count, long *out) {
    long res[256];
    int res_idx = 0;
    for (int idx = 0; idx < count; idx++) {
        char *token = tokens[idx];
        if (isDigit(token[0])) {
            long num;
            if (convert(token, &num) != NO_ERRORS) {
                printf("Ошибка перевода числа.\n");
                return INPUT_ERROR;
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
        if (isOperator(token[0]) && token[1] == '\0') {
            if (res_idx < 2) {
                printf("Ошибка выражения.\n");
                return INPUT_ERROR;
            }
            long y = res[res_idx - 1];
            res_idx--;
            long x = res[res_idx - 1];
            res_idx--; 
            long inter_res = 0;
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
            res_idx++;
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
            fprintf(file, "%c=%ld", 'A' + i, all_vars->vars[i]);
            first_var = 0;
        }
    }
    fprintf(file, " | %s\n", type);
    fclose(file);
    return NO_ERRORS;
}

errorCode calculateExpression(Variables *all_vars, const char *expr, long *res) {
    char polish[MAX_TOKENS][TOKEN_LEN];
    int count = 0;
    if (toPostfix(expr, polish, &count) != NO_ERRORS) {
        printf("Ошибка в данных.\n");
        return INPUT_ERROR;
    }
    if (calculatePostfix(all_vars, polish, count, res) != NO_ERRORS) {
        printf("Ошибка в данных.\n");
        return INPUT_ERROR;
    }
    return NO_ERRORS;
}