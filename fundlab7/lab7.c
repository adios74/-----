#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include "lab7.h"

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Неправильное количество аргументов.\n");
        return INPUT_ERROR;
    }
    char *fname1 = argv[1];
    char *fname2 = argv[2];
    FILE* file1 = fopen(fname1, "r");
    if (file1 == NULL) {
        printf("Ошибка открытия входного файла.\n");
        return FILE_ERROR;
    } 
    FILE* file2 = fopen(fname2, "w");
    if (file2 == NULL) {
        printf("Ошибка открытия выходного файла.\n");
        fclose(file1);
        return FILE_ERROR;
    }
    char buff[BUFSIZ];
    char ch, pch = 0;
    int started = 0;
    int sign = 1;
    char *ptr = buff;
    char *begin = buff;
    while ((ch = fgetc(file1)) != EOF) {
        if ((isSeparator(pch) || !started) && ch == '-') {
            started = 1;
            sign = -1;
        } else if (isalnum(ch)) {
            *ptr++ = ch;
            started = 1;
        } else if (!isalnum(ch) && isSeparator(ch) && isalnum(pch)) {
            *ptr = 0;
            while (*begin == '0' && begin != ptr - 1) {
                begin++;
            }
            int system;
            if (systemIdf(buff, &system) != NO_ERRORS) {
                fclose(file1);
                fclose(file2);
                return INPUT_ERROR;
            }
            long answer;
            long *ansptr = &answer;
            if (convert(buff, ansptr, system) == INPUT_ERROR) {
                fclose(file1);
                fclose(file2);
                return INPUT_ERROR;
            }
            if (sign == -1 && answer != 0) {
                fprintf(file2, "-%s %d -%ld\n", begin, system, answer);
            } else {
                fprintf(file2, "%s %d %ld\n", begin, system, answer);
            }
            ptr = buff;
            begin = buff;
            started = 0;
            sign = 1;
            pch = 0;
        } else if (!isalnum(ch) && !isSeparator(ch)) {
            printf("Недопустимые символы!\n");
            fclose(file1);
            fclose(file2);
            return INPUT_ERROR;
        }
        pch = ch;
    }
    if (ptr != buff) {
        *ptr = 0;
        begin = buff;
        while (*begin == '0' && begin != ptr - 1) {
            begin++;
        }
        int system;
        if (systemIdf(buff, &system) != NO_ERRORS) {
            fclose(file1);
            fclose(file2);
            return INPUT_ERROR;
        }
        long answer;
        long *ansptr = &answer;
        if (convert(buff, ansptr, system) == INPUT_ERROR) {
            fclose(file1);
            fclose(file2);
            return INPUT_ERROR;
        }
        if (sign == -1 && answer != 0) {
                fprintf(file2, "-%s %d -%ld\n", begin, system, answer);
        } else {
            fprintf(file2, "%s %d %ld\n", begin, system, answer);
        }
    }
    fclose(file1);
    fclose(file2);
    return NO_ERRORS;
}