#ifndef LAB5_H
#define LAB5_H

typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = -1,
    MEMORY_ERROR = -2,
    FORMATTING_ERROR = -3,
    FILE_ERROR = -4
} errorCode;

errorCode findBreakPoint(char *start, char **point);
errorCode formatLine(char *line, FILE* file2);

#endif