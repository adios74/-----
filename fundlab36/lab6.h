#ifndef LAB6_H
#define LAB6_H

typedef struct brackets {
    int top;
    int capacity;
    char *data;
}bracketStack; 

typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = 1,
    MEMORY_ERROR = 2,
    STACK_ERROR = 3,
    WRONG_BRACKET = 4
}errorCode;

errorCode bracketStackInit(bracketStack *stack, int capacity);
errorCode deleteBracketStack(bracketStack *stack);
int isBracketStackEmpty(bracketStack *stack);
errorCode pushBracket(bracketStack *stack, char ch);
char topBracket(bracketStack *stack);
errorCode checkString(const char *str);

#endif