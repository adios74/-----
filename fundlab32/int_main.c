#include <stdio.h>
#include <stdlib.h>
#define VECTOR_TYPE int
#include "lab2.h"

int copy_int(int value) {
    return value;
}

void delete_int(int value) {
    (void)value;
}

void print_vector(const char* name, Vector *v) {
    printf("%s: [", name);
    for (size_t i = 0; i < v->size; i++) {
        printf("%d", get_at_vector(v, i));
        if (i < v->size - 1) {
            printf(", ");
        }
    }
    printf("] (size=%zu, capacity=%zu)\n", v->size, v->capacity);
}

int main() {
    printf("1. create_vector:\n");
    Vector v1 = create_vector(2, copy_int, delete_int);
    print_vector("v1 (пустой)", &v1);
    
    printf("\n2. push_back_vector:\n");
    for (int i = 1; i <= 5; i++) {
        push_back_vector(&v1, i * 10);
        printf("Добавлен %d: ", i * 10);
        print_vector("v1", &v1);
    }

    printf("\n3. get_at_vector:\n");
    printf("v1[0] = %d\n", get_at_vector(&v1, 0));
    printf("v1[2] = %d\n", get_at_vector(&v1, 2));
    printf("v1[4] = %d\n", get_at_vector(&v1, 4));
    
    printf("\n4. delete_at_vector:\n");
    printf("Удаляем элемент с индексом 2 (значение 30):\n");
    delete_at_vector(&v1, 2);
    print_vector("v1 после удаления", &v1);
    
    printf("\n5. copy_vector:\n");
    Vector v2 = create_vector(1, copy_int, delete_int);
    copy_vector(&v2, &v1);
    print_vector("v2 (копия v1)", &v2);
    
    printf("\n6. copy_vector_new:\n");
    Vector *v3 = copy_vector_new(&v1);
    print_vector("v3 (новая копия)", v3);
    
    printf("\n7. is_equal_vector:\n");
    printf("v1 == v2: \n");
    if (is_equal_vector(&v1, &v2)) {
        printf("Векторы равны.");
    } else {
        printf("Векторы не равны.");
    }
    printf("\n");
    printf("v1 == v3: \n");
    if (is_equal_vector(&v1, v3)) {
        printf("Векторы равны.");
    } else {
        printf("Векторы не равны.");
    }
    printf("\n");
    
    push_back_vector(&v2, 999);
    printf("После изменения v2, v1 == v2: \n");
    if (is_equal_vector(&v1, &v2)) {
        printf("Векторы равны.");
    } else {
        printf("Векторы не равны.");
    }
    printf("\n");
        
    erase_vector(&v1);
    erase_vector(&v2);
    delete_vector(v3);
    
    return 0;
}