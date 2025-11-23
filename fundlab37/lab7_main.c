#include "lab7.h"
#include <stdio.h>
#include <string.h>

int main() {

    Variables all_vars;
    for (int i = 0; i < 26; i++) {
        all_vars.initialized[i] = 0;
    }
    FILE *file = fopen("lab7.txt", "w");
    if (file == NULL) {
        return FILE_ERROR;
    }
    fclose(file);
    char line[256];
    int line_num = 0;
    while (fgets(line, sizeof(line), stdin)) {
        line_num++;
        char initial_line[256];
        strcpy(initial_line, line);
        line[strcspn(line, "\n")] = '\0';
        char *ptr = line;
        while (*ptr == ' ' || *ptr == '\t') {
            ptr++;
        }
        if (*ptr == '\0') {
            continue;
        }
        if (strncmp(ptr, "print", 5) == 0) {
            char *ptr1 = strchr(ptr, '(');
            char *ptr2 = strchr(ptr, ')');
            if (!ptr1 || !ptr2 || ptr2 < ptr1) {
                printf("Ошибка в данных.\n");
                write(&all_vars, line_num, initial_line, "Error");
                continue;
            }
            char expression[256];
            int length = ptr2 - ptr1 - 1;
            strncpy(expression, ptr1 + 1, length);
            expression[length] = '\0';
            char polish[MAX_TOKENS][TOKEN_LEN];
            int count = 0;
            if (toPostfix(expression, polish, &count) != NO_ERRORS) {
                printf("Ошибка в данных.\n");
                write(&all_vars, line_num, initial_line, "Error");
                continue;
            }
            long long num;
            if (calculatePostfix(&all_vars, polish, count, &num) != NO_ERRORS) {
                printf("Ошибка в данных.\n");
                write(&all_vars, line_num, initial_line, "Error");
                continue;
            }
            printf("%lld\n", num);
            write(&all_vars, line_num, initial_line, "Print");
            continue;
        }
        if (isBigLetter(*ptr)) {
            char variable = *ptr;
            ptr++;
            while (*ptr == ' ' || *ptr == '\t') {
                ptr++;
            }
            char polish[MAX_TOKENS][TOKEN_LEN];
            int count = 0;
            if (toPostfix(ptr, polish, &count) != NO_ERRORS) {
                printf("Ошибка в данных.\n");
                write(&all_vars, line_num, initial_line, "Error");
                continue;
            }
            long long num;
            if (calculatePostfix(&all_vars, polish, count, &num) != NO_ERRORS) {
                printf("Ошибка в данных.\n");
                write(&all_vars, line_num, initial_line, "Error");
                continue;
            }
            int id = variable - 'A';
            all_vars.vars[id] = num;
            all_vars.initialized[id] = 1;
            write(&all_vars, line_num, initial_line, "Assignment");
            continue;
        }
        printf("Нет такой команды.\n");
        write(&all_vars, line_num, initial_line, "Error");
    }
    return 0;
}