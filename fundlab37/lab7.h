#ifndef LAB7_H
#define LAB7_H
#include <stdio.h>
#include <limits.h>

#define TOKEN_LEN 64
#define MAX_TOKENS 512

typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = 1,
    MEMORY_ERROR = 2,
    STACK_ERROR = 3,
    FILE_ERROR = 4,
    CONVERTION_ERROR = 5
}errorCode;

typedef struct {
    long vars[26];
    int initialized[26];
} Variables;

typedef struct {
    char *data;
    int top;
    int capacity;
} Stack;

errorCode stackInit(Stack *stack, int capacity);
errorCode deleteStack(Stack *stack);
int isStackEmpty(Stack *stack);
errorCode pushElement(Stack *stack, char c);
char popElement(Stack *stack);
char topElement(Stack *stack);
int isDigit(char c);
int isBigLetter(char c);
int isSmallLetter(char c);
int isSeparator(char c);
int precedence(char op);
int isOperator(char c);
errorCode power(int base, int num, long *out);
errorCode toPostfix(const char *expression, char res[][TOKEN_LEN], int *count);
errorCode calculatePostfix(Variables *all_vars, char tokens[][TOKEN_LEN], int count, long *out);
errorCode write(Variables *all_vars, int line_num, const char *text, const char *type);
errorCode calculateExpression(Variables *all_vars, const char *expr, long *res);

#endif
