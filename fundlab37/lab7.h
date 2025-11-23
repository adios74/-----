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
    FILE_ERROR = 4
}errorCode;

typedef struct {
    long long vars[26];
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
int isSeparator(char c);
int precedence(char op);
errorCode power(int base, int num, long long *out);
errorCode toPostfix(const char *expression, char res[][TOKEN_LEN], int *count);
errorCode calculatePostfix(Variables *all_vars, char tokens[][TOKEN_LEN], int count, long long *out);
errorCode write(Variables *all_vars, int line_num, const char *text, const char *type);

#endif
