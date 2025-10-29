#include <stdio.h>
#include "lab2.h"

int main() {
    
    printf("1.memchr:\n");
    char str1[] = "Hello World";
    char *result1 = memchr(str1, 'W', 11);
    if (result1) {
        printf("memchr('Hello World', 'W', 11) = %s\n", result1);
    } else {
        printf("memchr('Hello World', 'W', 11) = NULL\n");
    }
    
    printf("\n2.memcmp:\n");
    char str2a[] = "abc";
    char str2b[] = "abd";
    int result2 = memcmp(str2a, str2b, 3);
    printf("memcmp('abc', 'abd', 3) = %d\n", result2);
    
    printf("\n3.memcpy:\n");
    char src3[] = "Source";
    char dest3[10];
    memcpy(dest3, src3, 7);
    printf("   memcpy(dest, 'Source', 7) = %s\n", dest3);
    
    printf("\n4.memset:\n");
    char str4[10];
    memset(str4, 'A', 5);
    str4[5] = '\0';
    printf("   memset(str, 'A', 5) = %s\n", str4);
    
    printf("\n5.strncat:\n");
    char dest5[20] = "Hello";
    strncat(dest5, " World", 7);
    printf("   strncat('Hello', ' World', 7) = %s\n", dest5);
    
    printf("\n6.strchr:\n");
    char str6[] = "Test string";
    char *result6 = strchr(str6, 's');
    if (result6) {
        printf("strchr('Test string', 's') = %s\n", result6);
    } else {
        printf("strchr('Test string', 's') = NULL\n");
    }
    
    printf("\n7.strncmp:\n");
    char str7a[] = "apple";
    char str7b[] = "apples";
    int cmp7 = strncmp(str7a, str7b, 5);
    printf("   strncmp('apple', 'apples', 5) = %d\n", cmp7);
    
    printf("\n8.strncpy:\n");
    char src8[] = "Copy";
    char dest8[10];
    strncpy(dest8, src8, 8);
    printf("   strncpy(dest, 'Copy', 8) = %s\n", dest8);
    
    printf("\n9.strcspn:\n");
    char str9[] = "Hello123";
    size_t pos9 = strcspn(str9, "123");
    printf("   strcspn('Hello123', '123') = %zu\n", pos9);
    
    printf("\n10.strerror:\n");
    printf("   strerror(0) = '%s'\n", strerror(0));
    printf("   strerror(1) = '%s'\n", strerror(1));
    printf("   strerror(999) = '%s'\n", strerror(999));
    
    printf("\n11.strlen:\n");
    char str11[] = "Length test";
    size_t len11 = strlen(str11);
    printf("   strlen('Length test') = %zu\n", len11);
    
    printf("\n12.strpbrk:\n");
    char str12[] = "abc 123";
    char *result12 = strpbrk(str12, "0123456789");
    if (result12) {
        printf("strpbrk('abc 123', '0123456789') = %s\n", result12);
    } else {
        printf("strpbrk('abc 123', '0123456789') = NULL\n");
    }
    
    printf("\n13.strrchr:\n");
    char str13[] = "abc dce";
    char *result13 = strrchr(str13, 'c');
    if (result13) {
        printf("strrchr('abc dce', 'c') = %s\n", result13);
    } else {
        printf("strrchr('abc dce', 'c') = NULL\n");
    }
    
    printf("\n14.strstr:\n");
    char str14[] = "This is a test string";
    char *result14 = strstr(str14, "test");
    if (result14) {
        printf("strstr('This is a test string', 'test') = %s\n", result14);
    } else {
        printf("strstr('This is a test string', 'test') = NULL\n");
    }
    
    printf("\n15.strtok:\n");
    char str15[] = "token1,token2!token3;token4";
    char *token = strtok(str15, ";,!");
    printf("strtok('token1,token2,token3;token4', ';,!'):\n");
    while (token != NULL) {
        printf("%s\n", token);
        token = strtok(NULL, ",;!");
    }
    
    return 0;
}