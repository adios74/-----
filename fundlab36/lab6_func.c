#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "lab6.h"

errorCode bracketStackInit(bracketStack *stack, int capacity) {
    stack->data = (char *)malloc(capacity * sizeof(char));
    if (stack->data == NULL) {
        return MEMORY_ERROR;
    }
    stack->capacity = capacity;
    stack->top = -1;
    return NO_ERRORS;
}

errorCode deleteBracketStack(bracketStack *stack) {
    if (stack->data != NULL) {
        free(stack->data);
        stack->data = NULL;
        return NO_ERRORS;
    }
    return MEMORY_ERROR;
}

int isBracketStackEmpty(bracketStack *stack) {
    return stack->top == -1;
}

errorCode pushBracket(bracketStack *stack, char bracket) {
    if (stack->capacity <= (stack->top + 1)) {
        stack->capacity *= 2;
        stack->data = realloc(stack->data, stack->capacity * sizeof(char));
        if (stack->data == NULL) {
            return MEMORY_ERROR;
        }
    }
    stack->top += 1;
    stack->data[stack->top] = bracket;
    return NO_ERRORS;
}

char topBracket(bracketStack *stack) {
    if (stack->top != -1) {
        char bracket = stack->data[stack->top];
        stack->top -= 1;
        return bracket;
    }
    return ' ';
}

int isOpeningBracket(char ch) {
    if (ch == '(' || ch == '{' || ch == '['|| ch == '<') {
        return 1;
    }
    return 0;
}

int isClosingBracket(char ch) {
    if (ch == ')' || ch == '}' ||  ch == ']' || ch == '>') {
        return 1;
    }
    return 0;
}

errorCode checkBrackets(char ch, bracketStack *stack) {
    if (!isOpeningBracket(ch) && !isClosingBracket(ch)) {
        return NO_ERRORS;
    }
    if (isOpeningBracket(ch)) {
        pushBracket(stack, ch);
    } else if (isClosingBracket(ch)) {
        char last = topBracket(stack);
        if (ch == ')') {
            if (last == '(') {
                return NO_ERRORS;
            } else {
                return WRONG_BRACKET;
            }
        } else if (ch == ']') {
            if (last == '[') {
                return NO_ERRORS;
            } else {
                return WRONG_BRACKET;
            }
        } else if (ch == '}') {
            if (last == '{') {
                return NO_ERRORS;
            } else {
                return WRONG_BRACKET;
            }
        } else if (ch == '>') {
            if (last == '<') {
                return NO_ERRORS;
            } else {
                return WRONG_BRACKET;
            }
        }
    }
    return NO_ERRORS;
}

errorCode checkString(const char *str) {
    bracketStack stack;
    if (bracketStackInit(&stack, 10) != NO_ERRORS) {
        return STACK_ERROR;
    }
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        if (checkBrackets(str[i], &stack) != NO_ERRORS) {
            printf("Ошибка расстановки скобок в строке.\n");
            deleteBracketStack(&stack);
            return WRONG_BRACKET;
        }
    }
    if (!isBracketStackEmpty(&stack)) {
        printf("Ошибка расстановки скобок в строке.\n");
        deleteBracketStack(&stack);
        return WRONG_BRACKET;
    }
    deleteBracketStack(&stack);
    printf("Нет ошибок в расстановке скобок в строке.\n");
    return NO_ERRORS;
}
