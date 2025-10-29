#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lab5.h"

int main() {
    printf("Введите путь к входному файлу:  ");
    char filename1[BUFSIZ];
    scanf("%s", filename1);
    
    FILE* file1 = fopen(filename1, "r");
    if (file1 == NULL) {
        printf("Ошибка открытия входного файла.\n");
        return FILE_ERROR;
    }
    
    printf("Введите путь к выходному файлу:  ");
    char filename2[BUFSIZ];
    scanf("%s", filename2);
    
    FILE* file2 = fopen(filename2, "w");
    if (file2 == NULL) {
        printf("Ошибка открытия выходного файла.\n");
        fclose(file1);
        return FILE_ERROR;
    }

    char str[BUFSIZ];
    while (fgets(str, sizeof(str), file1) != NULL) {
        int initlength = strlen(str);
        if (initlength > 0 && str[initlength - 1] == '\n') {
            str[initlength - 1] = '\0';
            initlength--;
        }
        
        if (formatLine(str, file2) != NO_ERRORS) {
            printf("Ошибка форматирования строки.\n");
            fclose(file1);
            fclose(file2);
            return FORMATTING_ERROR;
        }
    }
    
    fclose(file1);
    fclose(file2);
    printf("Форматирование завершено успешно.\n");
    return NO_ERRORS;
}