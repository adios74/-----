#include <stdio.h>
#include <ctype.h>

int main() {
    FILE* fi = NULL;
    char buff[BUFSIZ];
    char ch, pch = 0;
    char *ptr = buff;
    if ((fi = fopen("1.txt", "r")) == NULL) {
        printf("Ошибка открытия файла\n");
        return 1;
    }
    while ((ch = fgetc(fi)) != EOF) {
        if (isalnum(ch)) {
            *ptr++ = ch;
        }
        if (!isalnum(ch) && isalnum(pch)) {
            *ptr = 0; // = '\0'
            printf("%s\n", buff);
            ptr = buff;
        }
    }
    return 0;
}

