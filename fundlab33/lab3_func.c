#include "lab3.h"

LinkedList create_list(void) {
    LinkedList l;
    l.head = l.tail = NULL;
    l.size = 0;
    return l;
}

void erase_list(LinkedList *list) {
    Node *cur = list->head;
    while (cur) {
        Node *n = cur->next;
        free(cur);
        cur = n;
    }
    list->head = list->tail = NULL;
    list->size = 0;
}

void delete_list(LinkedList *list) {
    erase_list(list);
}

errorCode push_back_list(LinkedList *list, LIST_TYPE value) {
    Node *n = (Node*)malloc(sizeof(Node));
    if (n == NULL) {
        return MEMORY_ERROR;
    }
    n->data = value;
    n->next = NULL;
    n->prev = list->tail;
    if (list->tail) {
        list->tail->next = n;
    } else {
        list->head = n;
    }
    list->tail = n;
    list->size++;
    return NO_ERRORS;
}

errorCode push_front_list(LinkedList *list, LIST_TYPE value) {
    Node *n = (Node*)malloc(sizeof(Node));
    if (n == NULL) {
        return MEMORY_ERROR;
    }
    n->data = value;
    n->prev = NULL;
    n->next = list->head;
    if (list->head) {
        list->head->prev = n;
    } else {
        list->tail = n;
    }
    list->head = n;
    list->size++;
    return NO_ERRORS;
}

LIST_TYPE* pop_back_list(LinkedList *list) {
    if (!list->tail) {
        printf("Список пуст.\n");
        return NULL;
    }
    Node *t = list->tail;
    LIST_TYPE *val = malloc(sizeof(LIST_TYPE));
    if (val == NULL) {
        return NULL;
    }
    *val = t->data;
    list->tail = t->prev;
    if (list->tail) {
        list->tail->next = NULL;
    } else {
        list->head = NULL;
    }
    free(t);
    list->size--;
    return val;
}

LIST_TYPE* pop_front_list(LinkedList *list) {
    if (!list->head) {
        printf("Список пуст.\n");
        return NULL;
    }
    Node *h = list->head;
    LIST_TYPE *val = malloc(sizeof(LIST_TYPE));
    if (val == NULL) {
        return NULL;
    }
    *val = h->data;
    list->head = h->next;
    if (list->head) {
        list->head->prev = NULL;
    } else {
        list->tail = NULL;
    }
    free(h);
    list->size--;
    return val;
}

LIST_TYPE* get_at_list(const LinkedList *list, size_t index) {
    if (index >= list->size) {
        printf("Индекс вне диапазона\n");
        return NULL;
    }
    Node *cur;
    size_t i;
    if (index < list->size / 2) {
        cur = list->head;
        for (i = 0; i < index; ++i) {
            cur = cur->next;
        }
    } else {
        cur = list->tail;
        for (i = list->size - 1; i > index; --i) {
            cur = cur->prev;
        }
    }
    LIST_TYPE *val = malloc(sizeof(LIST_TYPE));
    if (val == NULL) {
        return NULL;
    }
    *val = cur->data;
    return val;
}

errorCode insert_at_list(LinkedList *list, size_t index, LIST_TYPE value) {
    if (index > list->size) {
        fprintf(stderr, "Индекс вне диапазона\n");
        return INPUT_ERROR;
    }
    if (index == 0) { 
        push_front_list(list, value); 
        return NO_ERRORS;
    }
    if (index == list->size) { 
        push_back_list(list, value); 
        return NO_ERRORS; 
    }
    Node *cur;
    size_t i;
    if (index < list->size / 2) {
        cur = list->head;
        for (i = 0; i < index; ++i) {
            cur = cur->next;
        }
    } else {
        cur = list->tail;
        for (i = list->size - 1; i > index; --i) {
            cur = cur->prev;
        }
    }
    Node *n = (Node*)malloc(sizeof(Node));
    if (n == NULL) {
        return MEMORY_ERROR;
    }
    n->data = value;
    n->prev = cur->prev;
    n->next = cur;
    cur->prev->next = n;
    cur->prev = n;
    list->size++;
    return NO_ERRORS;
}

errorCode delete_at_list(LinkedList *list, size_t index) {
    if (index >= list->size) {
        fprintf(stderr, "Индекс вне диапазона\n");
        return INPUT_ERROR;
    }
    if (index == 0) { 
        LIST_TYPE *val = pop_front_list(list);
        if (val) {
            free(val);
        }
        return NO_ERRORS; 
    }
    if (index == list->size - 1) { 
        LIST_TYPE *val = pop_back_list(list);
        if (val) {
            free(val);
        }
        return NO_ERRORS; 
    }
    Node *cur;
    size_t i;
    if (index < list->size / 2) {
        cur = list->head;
        for (i = 0; i < index; ++i) {
            cur = cur->next;
        }
    } else {
        cur = list->tail;
        for (i = list->size - 1; i > index; --i) {
            cur = cur->prev;
        }
    }
    cur->prev->next = cur->next;
    cur->next->prev = cur->prev;
    free(cur);
    list->size--;
    return NO_ERRORS;
}

int is_equal_list(const LinkedList *l1, const LinkedList *l2) {
    if (l1->size != l2->size) {
        return 0;
    }
    Node *a = l1->head, *b = l2->head;
    while (a && b) {
        if (memcmp(&a->data, &b->data, sizeof(LIST_TYPE)) != 0) {
            return 0;
        }
        a = a->next; b = b->next;
    }
    return 1;
}