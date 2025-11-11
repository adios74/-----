#ifndef LAB2_H
#define LAB2_H
#include <stdlib.h>

#define INITIAL_SIZE 10

typedef struct Vector Vector;
struct Vector {
    int *data;
    size_t capacity;
    size_t size;
};

Vector *create_vector(size_t initialSize);
int get_at_vector(Vector *v, size_t index);
void push_back_vector(Vector *v, int value);
size_t vectorSize(Vector *v);
void delete_vector(Vector *v);

#endif