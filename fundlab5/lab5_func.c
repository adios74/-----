#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lab5.h"

int isNum(const char c) {
    if (c >= '0' && c <= '9') {
        return 1;
    }
    return 0;
}

conditionCode arabNum(FILE* file1, FILE* file2) {
    char c;
    while ((c = fgetc(file1)) != EOF) {
        if (!isNum(c)) {
            fprintf(file2, "%c", c);
        }
    }
    return NO_ERRORS;
}

int isLetter(const char c) {
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
        return 1;
    }
    return 0;
}

conditionCode latinLet(FILE* file1, FILE* file2) {
    char c;
    int count = 0;
    while ((c = getc(file1)) != EOF) {
        if (c == '\n') {
            fprintf(file2, "%d", count);
            fprintf(file2, "\n");
            count = 0;
        } else if (isLetter(c)) {
            count++;
        }
    }
    fprintf(file2, "%d", count);
    return NO_ERRORS;
}

conditionCode notAlNum(FILE* file1, FILE* file2) {
    int count = 0;
    char c;
    while ((c = getc(file1)) != EOF) {
        if (c == '\n') {
            fprintf(file2, "%d", count);
            fprintf(file2, "\n");
            count = 0;
        } else if (!isNum(c) && !isLetter(c) && c != ' ') {
            count++;
        }
    }
    fprintf(file2, "%d", count);
    return NO_ERRORS;
}

conditionCode hexadecimal(int x, char result[], int *len) {
    int a;
    int idx = 0;
    while (x != 0) {
        a = x % 16;
        if (a < 10) {
            result[idx] = (char) ('0' + a);
            idx++;
        } else {
            result[idx] = (char) ('A' + (a - 10));
            idx++;
        }
        x = x / 16;
    }
    *len = idx;
    return NO_ERRORS;
}

conditionCode toAsc(FILE* file1, FILE* file2) {
    char c;
    while ((c = getc(file1)) != EOF) {
        if (c == '\n') {
            fprintf(file2, "\n");
        } else if (!isNum(c)) {
            int len;
            char result[3];
            hexadecimal(c, result, &len);
            for (int i = len - 1; i >= 0; i--) {
                fprintf(file2, "%c", result[i]);                    
            }
        } else {
            fprintf(file2, "%c", c);
        }
    }
    return NO_ERRORS;
}