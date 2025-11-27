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

void push_stack(LinkedList *stack, LIST_TYPE value) { 
    push_back_list(stack, value); 
}

LIST_TYPE* pop_stack(LinkedList *stack) { 
    return pop_back_list(stack); 
}

LIST_TYPE* peek_stack(const LinkedList *stack) { 
    if (!stack->tail) {
        return NULL;
    }
    LIST_TYPE *val = malloc(sizeof(LIST_TYPE));
    if (val == NULL) {
        return NULL;
    }
    *val = stack->tail->data;
    return val;
}

void enqueue(LinkedList *queue, LIST_TYPE value) { 
    push_back_list(queue, value);
}

LIST_TYPE* dequeue(LinkedList *queue) { 
    return pop_front_list(queue); 
}

LIST_TYPE* peek_queue(const LinkedList *queue) { 
    if (!queue->head) {
        return NULL;
    }
    LIST_TYPE *val = malloc(sizeof(LIST_TYPE));
    if (val == NULL) {
        return NULL;
    }
    *val = queue->head->data;
    return val;
}

LinkedList copy_list(const LinkedList *src) {
    LinkedList dst = create_list();
    Node *cur = src->head;
    while (cur) {
        push_back_list(&dst, cur->data);
        cur = cur->next;
    }
    return dst;
}

int is_alpha_latin(const char *s) {
    if (!s || s[0] == '\0') {
        return 0;
    }
    size_t i;
    for (i = 0; s[i]; ++i) {
        if (!isalpha((unsigned char)s[i]) || !( (s[i] >= 'A' && s[i] <= 'Z') || (s[i] >= 'a' && s[i] <= 'z') )) {
            return 0;
        }
    }
    return 1;
}

int is_alpha_latin_or_empty(const char *s) {
    if (!s) {
        return 0;
    }
    if (s[0] == '\0') {
        return 1;
    }
    return is_alpha_latin(s);
}

int valid_date(int d, int m, int y) {
    if (y < 1900 || y > 2025) {
        return 0;
    }
    if (m < 1 || m > 12) {
        return 0;
    }
    if (d < 1 || d > 31) {
        return 0;
    }
    return d;
}

int valid_gender(char c) {
    return (c == 'M' || c == 'W');
}

int id_unique(const LinkedList *list, int id) {
    Node *cur = list->head;
    while (cur) {
        if (cur->data.id == id) {
            return 0;
        }
        cur = cur->next;
    }
    return 1;
}

void print_liver(const Liver *l) {
    if (strlen(l->patronymic)) {
        printf("%d | %s %s %s | %02d.%02d.%04d | %c | %.2f\n",
           l->id, l->surname, l->name, l->patronymic, l->day, l->month, l->year, l->gender, l->income);
    } else {
        printf("%d | %s %s - | %02d.%02d.%04d | %c | %.2f\n",
           l->id, l->surname, l->name, l->day, l->month, l->year, l->gender, l->income);
    }
}

int liver_compare_age(const Liver *a, const Liver *b) {
    if (a->year != b->year) {
        return a->year - b->year;
    }
    if (a->month != b->month) {
        return a->month - b->month;
    }
    return a->day - b->day;
}

void insert_by_age(LinkedList *list, LIST_TYPE v) {
    Node *cur = list->head;
    size_t idx = 0;
    while (cur && liver_compare_age(&cur->data, &v) > 0) {
        cur = cur->next; 
        idx++;
    }
    insert_at_list(list, idx, v);
}