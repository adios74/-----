#include <stdio.h>
#include <stdlib.h>
#define VECTOR_TYPE double
#include "lab2.h"

double copy_double(double value) {
    return value;
}

void delete_double(double value) {
    (void)value;
}

void print_double_vector(const char* name, Vector *v) {
    printf("%s: [", name);
    for (size_t i = 0; i < v->size; i++) {
        printf("%.2f", get_at_vector(v, i));
        if (i < v->size - 1) {
            printf(", ");
        }
    }
    printf("] (size=%zu, capacity=%zu)\n", v->size, v->capacity);
}

int main() {
    printf("1. create_vector:\n");
    Vector v1 = create_vector(3, copy_double, delete_double);
    double numbers[] = {1.5, 2.7, 3.1, 4.9, 5.2};
    for (int i = 0; i < 5; i++) {
        push_back_vector(&v1, numbers[i]);
    }
    print_double_vector("v1", &v1);

    printf("\n2. delete_at_vector:\n");
    printf("Удаляем элемент с индексом 1 (2.70):\n");
    delete_at_vector(&v1, 1);
    print_double_vector("v1 после удаления", &v1);
    
    printf("\n3. push_back_vector:\n");
    printf("Добавляем 6.8 в конец\n");
    push_back_vector(&v1, 6.8);
    print_double_vector("v1 с 6.8", &v1);
    
    printf("\n4. copy_vector_new:\n");
    Vector *v2 = copy_vector_new(&v1);
    print_double_vector("v2 (копия v1)", v2);
    
    printf("\n5. is_equal_vector:\n");
    printf("v1 == v2: \n");
    if (is_equal_vector(&v1, v2)) {
        printf("Векторы равны.");
    } else {
        printf("Векторы не равны.");
    }
    printf("\n");

    Vector v3 = create_vector(5, copy_double, delete_double);
    double numbers2[] = {1.5, 3.1, 4.9, 5.2, 6.8};
    for (int i = 0; i < 5; i++) {
        push_back_vector(&v3, numbers2[i]);
    }
    print_double_vector("v3", &v3);
    printf("v1 == v3: \n");
    if (is_equal_vector(&v1, &v3)) {
        printf("Векторы равны.");
    } else {
        printf("Векторы не равны.");
    }
    printf("\n");
    
    printf("\n6. Точное сравнение double:\n");
    Vector v4 = create_vector(3, copy_double, delete_double);
    double exact_numbers[] = {1.0, 2.0, 3.0};
    for (int i = 0; i < 3; i++) {
        push_back_vector(&v4, exact_numbers[i]);
    }
    
    Vector v5 = create_vector(3, copy_double, delete_double);
    for (int i = 0; i < 3; i++) {
        push_back_vector(&v5, exact_numbers[i]);
    }
    print_double_vector("v4", &v4);
    print_double_vector("v5", &v5);
    printf("v4 == v5: \n");
    if (is_equal_vector(&v4, &v5)) {
        printf("Векторы равны.");
    } else {
        printf("Векторы не равны.");
    }
    printf("\n");
    
    printf("\n7. Сравнение с погрешностью:\n");
    Vector v6 = create_vector(2, copy_double, delete_double);
    push_back_vector(&v6, 1.0);
    push_back_vector(&v6, 2.0);
    
    Vector v7 = create_vector(2, copy_double, delete_double);
    push_back_vector(&v7, 1.0 + 1e-10);
    push_back_vector(&v7, 2.0 + 1e-10);
    
    print_double_vector("v6", &v6);
    print_double_vector("v7 (v6 + 1e-10)", &v7);
    printf("v6 == v7: \n");
    if (is_equal_vector(&v6, &v7)) {
        printf("Векторы равны (разница < 1e-12).");
    } else {
        printf("Векторы не равны (разница > 1e-12).");
    }
    printf("\n");
    
    printf("\n8. Работа с пустыми векторами:\n");
    Vector empty1 = create_vector(5, copy_double, delete_double);
    Vector empty2 = create_vector(3, copy_double, delete_double);
    print_double_vector("empty1", &empty1);
    print_double_vector("empty2", &empty2);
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
    erase_vector(&v4);
    erase_vector(&v5);
    erase_vector(&v6);
    erase_vector(&v7);
    erase_vector(&empty1);
    erase_vector(&empty2);
    
    return 0;
}