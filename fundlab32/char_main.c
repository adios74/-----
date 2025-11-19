#include <stdio.h>
#include <stdlib.h>
#define VECTOR_TYPE char
#include "lab2.h"

char copy_char(char value) {
    return value;
}

void delete_char(char value) {
    (void)value;
}

void print_char_vector(const char* name, Vector *v) {
    printf("%s: [", name);
    for (size_t i = 0; i < v->size; i++) {
        printf("'%c'", get_at_vector(v, i));
        if (i < v->size - 1) {
            printf(", ");
        }
    }
    printf("] (size=%zu, capacity=%zu)\n", v->size, v->capacity);
}

int main() {
    printf("1. create_vector:\n");
    Vector v1 = create_vector(3, copy_char, delete_char);
    char word[] = "HELLO";
    for (int i = 0; word[i] != '\0'; i++) {
        push_back_vector(&v1, word[i]);
    }
    print_char_vector("v1", &v1);

    printf("\n2. delete_at_vector:\n");
    printf("Удаляем 'L' (индекс 2):\n");
    delete_at_vector(&v1, 2);
    print_char_vector("v1 после удаления", &v1);
    
    printf("\n3. push_back_vector:\n");
    printf("Добавляем 'P' в конец\n");
    push_back_vector(&v1, 'P');
    print_char_vector("v1 с 'P'", &v1);
    
    printf("\n4. copy_vector_new:\n");
    Vector *v2 = copy_vector_new(&v1);
    print_char_vector("v2 (копия v1)", v2);
    
    printf("\n5. is_equal_vector:\n");
    printf("v1 == v2: \n");
    if (is_equal_vector(&v1, v2)) {
        printf("Векторы равны.");
    } else {
        printf("Векторы не равны.");
    }
    printf("\n");

    Vector v3 = create_vector(5, copy_char, delete_char);
    char word2[] = "HELPO";
    for (int i = 0; word2[i] != '\0'; i++) {
        push_back_vector(&v3, word2[i]);
    }
    print_char_vector("v3", &v3);
    printf("v1 == v3: \n");
    if (is_equal_vector(&v1, &v3)) {
        printf("Векторы равны.");
    } else {
        printf("Векторы не равны.");
    }
    printf("\n");
    
    printf("\n6. Работа с пустыми векторами:\n");
    Vector empty1 = create_vector(5, copy_char, delete_char);
    Vector empty2 = create_vector(3, copy_char, delete_char);
    print_char_vector("empty1", &empty1);
    print_char_vector("empty2", &empty2);
    printf("empty1 == empty2: \n");
    if (is_equal_vector(&empty1, &empty2)) {
        printf("Векторы равны.");
    } else {
        printf("Векторы не равны.");
    }
    printf("\n");
    
    erase_vector(&v1);
    delete_vector(v2);
    erase_vector(&v3);
    erase_vector(&empty1);
    erase_vector(&empty2);
    return 0;
}