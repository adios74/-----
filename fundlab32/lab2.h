#ifndef LAB2_H
#define LAB2_H
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#ifndef VECTOR_TYPE
#error "VECTOR_TYPE is not defined"
#endif

typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = 1,
    MEMORY_ERROR = 2,
    VECTOR_ERROR = 3
} errorCode;

typedef struct {
    VECTOR_TYPE *data;
    size_t size;
    size_t capacity;
    VECTOR_TYPE (*CopyVoidPtr)(VECTOR_TYPE);
    void (*DeleteVoidPtr)(VECTOR_TYPE);
} Vector;

Vector create_vector(size_t initial_capacity, VECTOR_TYPE (*CopyFunc)(VECTOR_TYPE), void (*DeleteFunc)(VECTOR_TYPE));
errorCode erase_vector(Vector *v);
int is_equal_vector(const Vector *v1, const Vector *v2);
errorCode copy_vector(Vector *dest, const Vector *src);
Vector *copy_vector_new(const Vector *src);
errorCode push_back_vector(Vector *v, VECTOR_TYPE value);
errorCode delete_at_vector(Vector *v, size_t index);
VECTOR_TYPE get_at_vector(const Vector *v, size_t index);
errorCode delete_vector(Vector *v);

#endif