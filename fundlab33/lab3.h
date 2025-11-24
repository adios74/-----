#ifndef LAB3_H
#define LAB3_H
#include <stdio.h>
#include <stddef.h>

typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = 1,
    MEMORY_ERROR = 2,
    VECTOR_ERROR = 3
} errorCode;

typedef struct {
    unsigned int id;
    char surname[64];
    char name[64];
    char patronymic[64];
    int day, month, year;
    char sex;
    double income;
} Liver;

typedef Liver LIST_TYPE;

typedef struct {
    LIST_TYPE data;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    size_t size;
} LinkedList;

LinkedList create_list(void);
erase_list(LinkedList *list);
void delete_list(LinkedList *list);
void push_back_list(LinkedList *list, LIST_TYPE value);
void push_front_list(LinkedList *list, LIST_TYPE value);
pop_back_list(LinkedList *list); 
pop_front_list(LinkedList *list);
void insert_at_list(LinkedList *list, size_t index, LIST_TYPE value);
void delete_at_list(LinkedList *list, size_t index);
double get_at_list(const LinkedList *list, size_t index);
int is_equal_list(const LinkedList *l1, const LinkedList *l2);
void push_stack(LinkedList *stack, LIST_TYPE value);
pop_stack(LinkedList *stack);
double peek_stack(const LinkedList *stack);
void enqueue(LinkedList *queue, LIST_TYPE value);
dequeue(LinkedList *queue);
peek_queue(const LinkedList *queue);

#endif