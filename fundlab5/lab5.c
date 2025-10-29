#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lab5.h"

int main(int argc, char* argv[]) {
    if (argc <= 2 || argc > 4) {
        printf("Неправильное количество аргументов.\n");
        return INPUT_ERROR;
    }
    char *fname1;
    char *fname2;
    int memory = 0;
    if (strlen(argv[1]) == 3 && argv[1][1] == 'n') {
        if (argc != 4) {
        printf("Неправильное количество аргументов.\n");
        return INPUT_ERROR;
        }
        fname1 = argv[2];
        fname2 = argv[3];
    } else if (strlen(argv[1]) == 2) {
        if (argc != 3) {
        printf("Неправильное количество аргументов.\n");
        return INPUT_ERROR;
        }
        fname1 = argv[2];
        char *pref = "out_";
        fname2 = (char*)malloc(sizeof(pref) + sizeof(argv[2]) + 1);
        memory = 1;
        if (!fname2) {
            printf("Ошибка выделения памяти.\n");
            return MEMORY_ERROR;
        }
        strcpy(fname2, pref);
        strcat(fname2, argv[2]);
    }
    FILE* file1 = fopen(fname1, "r");
    if (file1 == NULL) {
        printf("Ошибка открытия входного файла.\n");
        if (memory) {
            free(fname2);
        }
        return FILE_ERROR;
    }
    FILE* file2 = fopen(fname2, "w");
    if (file2 == NULL) {
        printf("Ошибка открытия выходного файла.\n");
        fclose(file1);
        return FILE_ERROR;
    }
    if (memory) {
        free(fname2);
    }
    if (strcmp(argv[1], "-d") == 0 || strcmp(argv[1], "/d") == 0 || strcmp(argv[1], "-nd") == 0 || strcmp(argv[1], "/nd") == 0) {
        if (arabNum(file1, file2) != NO_ERRORS) {
            printf("Ошибка работы с файлом.\n");
            fclose(file1);
            fclose(file2);
            return FILE_ERROR;
        }
        printf("Арабские цифры исключены.\n");
    } else if (strcmp(argv[1], "-i") == 0 || strcmp(argv[1], "/i") == 0 || strcmp(argv[1], "-ni") == 0 || strcmp(argv[1], "/ni") == 0) {
        if (latinLet(file1, file2) != NO_ERRORS) {
            printf("Ошибка работы с файлом.\n");
            fclose(file1);
            fclose(file2);
            return FILE_ERROR;
        }
        printf("Количество букв латинского алфавита посчитано.\n");
    } else if (strcmp(argv[1], "-s") == 0 || strcmp(argv[1], "/s") == 0 || strcmp(argv[1], "-ns") == 0 || strcmp(argv[1], "/ns") == 0) {
        if (notAlNum(file1, file2) != NO_ERRORS) {
            printf("Ошибка работы с файлом.\n");
            fclose(file1);
            fclose(file2);
            return FILE_ERROR;
        }
        printf("Количество символов, отличных от букв латинского алфавита, арабских цифр и пробела посчитано.\n");
    } else if (strcmp(argv[1], "-a") == 0 || strcmp(argv[1], "/a") == 0 || strcmp(argv[1], "-na") == 0 || strcmp(argv[1], "/na") == 0) {
        if (toAsc(file1, file2) != NO_ERRORS) {
            printf("Ошибка работы с файлом.\n");
            fclose(file1);
            fclose(file2);
            return FILE_ERROR;
        }
        printf("Символы заменены ASCII кодом, записанным в системе счисления с основанием 16.\n");
    } else {
        printf("Некорректные аргументы.\n");
        fclose(file1);
        fclose(file2);
        return INPUT_ERROR;
    }
    fclose(file1);
    fclose(file2);
    return 0;
}