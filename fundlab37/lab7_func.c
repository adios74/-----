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