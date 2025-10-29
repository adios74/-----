#include <stdio.h>
#include "lab3.h"

int main() {
    char buffer[BUFSIZ];
    
    printf("1. %%Ro\n");
    oversprintf(buffer, "oversprintf(\"%%Ro\", 42) = %Ro", 42);
    printf("%s\n", buffer);
    oversprintf(buffer, "oversprintf(\"%%Ro\", 3999) = %Ro", 3999);
    printf("%s\n", buffer);
    
    printf("\n2. %%Zr\n");
    oversprintf(buffer, "oversprintf(\"%%Zr\", 10) = %Zr", 10);
    printf("%s\n", buffer);
    oversprintf(buffer, "oversprintf(\"%%Zr\", 20) = %Zr", 20);
    printf("%s\n", buffer);
    
    printf("\n3. %%Cv\n");
    oversprintf(buffer, "oversprintf(\"%%Cv\", 255, 16) = %Cv", 255, 16);
    printf("%s\n", buffer);
    oversprintf(buffer, "oversprintf(\"%%Cv\", 255, 2) = %Cv", 255, 2);
    printf("%s\n", buffer);
    
    printf("\n4. %%CV\n");
    oversprintf(buffer, "oversprintf(\"%%CV\", 255, 16) = %CV", 255, 16);
    printf("%s\n", buffer);
    oversprintf(buffer, "oversprintf(\"%%CV\", 255, 8) = %CV", 255, 8);
    printf("%s\n", buffer);
    
    printf("\n5. %%to\n");
    oversprintf(buffer, "oversprintf(\"%%to\", \"ff\", 16) = %to", "ff", 16);
    printf("%s\n", buffer);
    oversprintf(buffer, "oversprintf(\"%%to\", \"1010\", 2) = %to", "1010", 2);
    printf("%s\n", buffer);
    
    printf("\n6. %%TO\n");
    oversprintf(buffer, "oversprintf(\"%%TO\", \"FF\", 16) = %TO", "FF", 16);
    printf("%s\n", buffer);
    oversprintf(buffer, "oversprintf(\"%%TO\", \"77\", 8) = %TO", "77", 8);
    printf("%s\n", buffer);
    
    printf("\n7. %%mi\n");
    oversprintf(buffer, "oversprintf(\"%%mi\", 123) = %mi", 123);
    printf("%s\n", buffer);
    oversprintf(buffer, "oversprintf(\"%%mi\", -1) = %mi", -1);
    printf("%s\n", buffer);
    
    printf("\n8. %%mu\n");
    oversprintf(buffer, "oversprintf(\"%%mu\", 456) = %mu", 456);
    printf("%s\n", buffer);
    oversprintf(buffer, "oversprintf(\"%%mu\", 0xFFFFFFFF) = %mu", 0xFFFFFFFF);
    printf("%s\n", buffer);
    
    printf("\n9. %%mf\n");
    float f = 3.14f;
    oversprintf(buffer, "oversprintf(\"%%mf\", 3.14f) = %mf", f);
    printf("%s\n", buffer);
    
    printf("\n10. %%md\n");
    double d = 2.71828;
    oversprintf(buffer, "oversprintf(\"%%md\", 2.71828) = %md", d);
    printf("%s\n", buffer);
    printf("\n");
    
    printf("1. overfprintf(stdout, \"%%Ro\", 99) = ");
    overfprintf(stdout, "%Ro\n", 99);
    printf("\n");
    
    printf("2. overfprintf(stdout, \"%%Zr\", 15) = ");
    overfprintf(stdout, "%Zr\n", 15);
    printf("\n");
    
    printf("3. overfprintf(stdout, \"%%Cv\", 100, 10) = ");
    overfprintf(stdout, "%Cv\n", 100, 10);
    printf("\n");
    
    printf("4. overfprintf(stdout, \"%%CV\", 100, 16) = ");
    overfprintf(stdout, "%CV\n", 100, 16);
    printf("\n");
    
    printf("5. overfprintf(stdout, \"%%to\", \"6a\", 16) = ");
    overfprintf(stdout, "%to\n", "6a", 16);
    printf("\n");
    
    printf("6. overfprintf(stdout, \"%%TO\", \"3E8\", 16) = ");
    overfprintf(stdout, "%TO\n", "3E8", 16);
    printf("\n");
    
    printf("7. overfprintf(stdout, \"%%mi\", -123) = ");
    overfprintf(stdout, "%mi\n", -123);
    printf("\n");
    
    printf("8. overfprintf(stdout, \"%%mu\", 0x12345678) = ");
    overfprintf(stdout, "%mu\n", 0x12345678);
    printf("\n");
    
    printf("9. overfprintf(stdout, \"%%mf\", 1.5f) = ");
    overfprintf(stdout, "%mf\n", 1.5f);
    printf("\n");
    
    printf("10. overfprintf(stdout, \"%%md\", 123.456) = ");
    overfprintf(stdout, "%md\n", 123.456);
        
    return 0;
}