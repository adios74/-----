#ifndef LAB3_H
#define LAB3_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdio.h>

#define MAX_STR 128

typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = 1,
    MEMORY_ERROR = 2,
    STACK_ERROR = 3,
    FILE_ERROR = 4,
    CONVERTION_ERROR = 5
}errorCode;

typedef struct {
    int id;
    char surname[MAX_STR];
    char name[MAX_STR];
    char patronymic[MAX_STR];
    int day, month, year;
    char gender;
    double income;
} Liver;

typedef Liver LIST_TYPE;

typedef struct Node {
    LIST_TYPE data;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    size_t size;
} LinkedList;

typedef struct {
    LinkedList *arr;
    size_t size;
    size_t cap;
} SnapStack;

LinkedList create_list(void);
void erase_list(LinkedList *list);
void delete_list(LinkedList *list);
errorCode push_back_list(LinkedList *list, LIST_TYPE value);
errorCode push_front_list(LinkedList *list, LIST_TYPE value);
LIST_TYPE* pop_back_list(LinkedList *list);
LIST_TYPE* pop_front_list(LinkedList *list);
errorCode insert_at_list(LinkedList *list, size_t index, LIST_TYPE value);
errorCode delete_at_list(LinkedList *list, size_t index);
LIST_TYPE* get_at_list(const LinkedList *list, size_t index);
int is_equal_list(const LinkedList *l1, const LinkedList *l2);
void push_stack(LinkedList *stack, LIST_TYPE value);
LIST_TYPE* pop_stack(LinkedList *stack);
LIST_TYPE* peek_stack(const LinkedList *stack);
void enqueue(LinkedList *queue, LIST_TYPE value);
LIST_TYPE* dequeue(LinkedList *queue);
LIST_TYPE* peek_queue(const LinkedList *queue);
LinkedList copy_list(const LinkedList *src);
int is_alpha_latin(const char *s);
int is_alpha_latin_or_empty(const char *s);
int valid_date(int d, int m, int y);
int valid_gender(char c);
int id_unique(const LinkedList *list, int id);
void insert_by_age(LinkedList *list, LIST_TYPE v);
errorCode load_from_file(const char *path, LinkedList *list);
int save_to_file(const char *path, const LinkedList *list);
errorCode snap_init(SnapStack *s);
errorCode snap_free(SnapStack *s);
errorCode snap_push(SnapStack *s, const LinkedList *lst);
errorCode snap_pop(SnapStack *s);
LinkedList snap_top(const SnapStack *s);
void print_all(const LinkedList *list);
void find_by_id(const LinkedList *list, int id);
void find_by_surname(const LinkedList *list, const char *surname);
errorCode read_liver_from_input(Liver *liver, LinkedList *list, int check_unique_id);
errorCode convertToLong(const char* num, long *answer);
errorCode convertToInt(const char* num, int *answer);
errorCode convertToDouble(const char* num, double *answer);
void print_liver(const Liver *l);
void clean_input_string(char *buffer);

#endif