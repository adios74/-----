#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "lab2.h"

Vector create_vector(size_t initial_capacity, VECTOR_TYPE (*CopyFunc)(VECTOR_TYPE), void (*DeleteFunc)(VECTOR_TYPE)) {
    Vector v;
    v.data = (VECTOR_TYPE*)malloc(initial_capacity * sizeof(VECTOR_TYPE));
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

errorCode erase_vector(Vector *v) {
    if (v == NULL) {
        return INPUT_ERROR;
    }
    if (v->data != NULL) {
        if (v->DeleteVoidPtr != NULL) {
            for (size_t i = 0; i < v->size; i++) {
                v->DeleteVoidPtr(v->data[i]);
            }
        }
        free(v->data);
    }
    v->data = NULL;
    v->capacity = 0;
    v->size = 0;
    return NO_ERRORS;
}

int is_equal_vector(const Vector *v1, const Vector *v2) {
    if (v1 == NULL || v2 == NULL) {
        return 0;
    }
    if (v1 == v2) {
        return 1;
    }
    if (v1->size != v2->size) {
        return 0;
    }
    #if defined(VECTOR_TYPE)
        #if VECTOR_TYPE == int || VECTOR_TYPE == char
        for (size_t i = 0; i < v1->size; i++) {
            if (v1->data[i] != v2->data[i]) {
                return 0;
            }
        }
        return 1;
        #elif VECTOR_TYPE == double
        for (size_t i = 0; i < v1->size; i++) {
            double difference = v1->data[i] - v2->data[i];
            if (fabs(difference) >= 1e-12) {
                return 0;
            }
        }
        return 1;
        #else
        #error "VECTOR_TYPE is not supported."
        #endif
    #else
    #error "VECTOR_TYPE is not defined."
    #endif
}

errorCode push_back_vector(Vector *v, VECTOR_TYPE value) {
    if (v == NULL) {
        return INPUT_ERROR;
    }
    if (v->size == v->capacity) {
        if (v->capacity == 0) {
            v->capacity = 1;
        } else {
            v->capacity *= 2;
        }
        VECTOR_TYPE *newdata = (VECTOR_TYPE*)realloc(v->data, v->capacity * sizeof(VECTOR_TYPE));
        if (newdata == NULL) {
            return MEMORY_ERROR;
        }
        v->data = newdata;
    }
    if (v->CopyVoidPtr != NULL) {
        v->data[v->size] = v->CopyVoidPtr(value);
    } else {
        v->data[v->size] = value;
    }
    v->size += 1;
    return NO_ERRORS;
}

errorCode delete_at_vector(Vector *v, size_t index) {
    if (v == NULL) {
        return INPUT_ERROR;
    }
    if (v->size <= index) {
        return VECTOR_ERROR;
    }
    if (v->DeleteVoidPtr != NULL) {
        v->DeleteVoidPtr(v->data[index]);
    }
    for (size_t i = index; i < v->size - 1; i++) {
        v->data[i] = v->data[i + 1];
    }
    v->size -= 1;
    return NO_ERRORS;
}

VECTOR_TYPE get_at_vector(const Vector *v, size_t index) {
    if (v == NULL || index >= v->size) {
        printf("Нет такого индекса.\n");
        return 0;
    }
    return v->data[index];
}

errorCode delete_vector(Vector *v) {
    if (v == NULL) {
        return INPUT_ERROR;
    }
    if (erase_vector(v) != NO_ERRORS) {
        return VECTOR_ERROR;
    }
    free(v);
    return NO_ERRORS;
}

errorCode copy_vector(Vector *dest, const Vector *src) {
    if (dest == NULL || src == NULL) {
        return INPUT_ERROR;
    }
    if (dest == src) {
        return NO_ERRORS;
    }
    if (dest->capacity <= src->size) {
        VECTOR_TYPE *newdata = (VECTOR_TYPE*)realloc(dest->data, src->size * sizeof(VECTOR_TYPE));
        if (newdata == NULL) {
            return MEMORY_ERROR;
        }
        dest->data = newdata;
        dest->capacity = src->size;
    } 
    if (dest->DeleteVoidPtr != NULL) {
        for (size_t i = 0; i < dest->size; i++) {
            dest->DeleteVoidPtr(dest->data[i]);
        }
    }
    for (size_t i = 0; i < src->size; i++) {
        if (dest->CopyVoidPtr != NULL) {
            dest->data[i] = dest->CopyVoidPtr(src->data[i]);
        } else {
            dest->data[i] = src->data[i];
        } 
    }
    
    dest->size = src->size;
    return NO_ERRORS;
}

Vector *copy_vector_new(const Vector *src) {
    if (src == NULL) {
        return NULL;
    }
    Vector *dest = (Vector*)malloc(sizeof(Vector));
    if (dest == NULL) {
        return NULL;
    }
    *dest = create_vector(src->capacity, src->CopyVoidPtr, src->DeleteVoidPtr);
    if (dest->data == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < src->size; i++) {
        if (dest->CopyVoidPtr != NULL) {
            dest->data[i] = dest->CopyVoidPtr(src->data[i]);
        } else {
            dest->data[i] = src->data[i];
        } 
    }
    dest->size = src->size;
    return dest;
}