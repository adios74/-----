#include <stdio.h>
#define VECTOR_TYPE int
#include "lab2.h"

Vector create_vector(size_t initial_capacity, VECTOR_TYPE (*CopyFunc)(VECTOR_TYPE), void (*DeleteFunc)(VECTOR_TYPE)) {
    Vector v;
    v.data = (Vector *)malloc(initial_capacity * sizeof(Vector));
    if (v.data == NULL) {
        v.size = 0;
        v.capacity = 0;
        v.CopyVoidPtr = NULL;
        v.DeleteVoidPtr = NULL;
        return v;
    }
    v.size = 0;
    v.capacity = initial_capacity;
    v.CopyVoidPtr = CopyFunc;
    v.DeleteVoidPtr = DeleteFunc;
    return v;
}

void erase_vector(Vector *v) {
    if (v->data != 0 && v->DeleteVoidPtr != NULL) {
        for (size_t i = 0; i < v->size; i++) {
            v->DeleteVoidPtr(v->data[i]);
        }
        free(v->data);
        v->data = NULL;
    }
    v->capacity = 0;
    v->size = 0;
}

int is_equal_vector(const Vector *v1, const Vector *v2) {
    if (v1 == NULL || v2 == NULL) {
        return 0;
    }
    if (v1 == v2) {
        return 1;
    }
    if (v1->size == v2->size) {
        for (size_t i = 0; i < v1->size; i++) {
            if (v1->data[i] != v2->data[i]) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}


