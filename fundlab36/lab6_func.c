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

