#include <stdio.h>
#include "lab4.h"

int main() {
    int num1, num2, num3;
    unsigned int unum1;
    char str1[50];
    
    printf("oversscanf\n");

    oversscanf("XIV", "%Ro", &num1);
    printf("XIV = %d\n", num1);
    
    oversscanf("XCIX", "%Ro", &num1);
    printf("XCIX = %d\n", num1);
    
    oversscanf("101001", "%Zr", &unum1);
    printf("101001 = %u\n", unum1);
    
    oversscanf("010101", "%Zr", &unum1);
    printf("010101 = %u\n", unum1);
    
    oversscanf("ff", "%Cv", &num1, 16);
    printf("ff base16 = %d\n", num1);
    
    oversscanf("1010", "%Cv", &num1, 2);
    printf("1010 base2 = %d\n", num1);
    
    oversscanf("FF", "%CV", &num1, 16);
    printf("FF base16 = %d\n", num1);
    
    oversscanf("1A", "%CV", &num1, 16);
    printf("1A base16 = %d\n", num1);
    
    oversscanf("XII 10101 42", "%Ro %Zr %d", &num1, &unum1, &num2);
    printf("XII 10101 42 = %d %u %d\n", num1, unum1, num2);
    
    oversscanf("V 1001 test", "%Ro %Zr %s", &num1, &unum1, str1);
    printf("V 1001 test = %d %u %s\n", num1, unum1, str1);
    
    printf("\noverfscanf tests\n");
    
    FILE *file = fopen("test.txt", "w+");
    if (file) {
        fprintf(file, "XXV 10001 ff 37\n");
        fprintf(file, "XL 0101 1A hello\n");
        rewind(file);
        
        overfscanf(file, "%Ro %Zr %Cv %d", &num1, &unum1, &num2, 16, &num3);
        printf("XXV 10001 ff 37 = %d %u %d %d\n", num1, unum1, num2, num3);
        
        overfscanf(file, "%Ro %Zr %CV %s", &num1, &unum1, &num2, 16, str1);
        printf("XL 0101 1A hello = %d %u %d %s\n", num1, unum1, num2, str1);
        
        fclose(file);
        remove("test.txt");
    }
    
    return 0;
}