#include "lab3.h"
#include <limits.h>
#include <math.h>

errorCode convertToLong(const char* num, long *answer) {
    if (num == NULL || answer == NULL) {
        return CONVERTION_ERROR;
    }
    char buffer[128];
    strncpy(buffer, num, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
    
    clean_input_string(buffer);
    
    if (buffer[0] == '\0') {
        return CONVERTION_ERROR;
    }
    char *end;
    long long x = strtol(buffer, &end, 10);
    if (*end != '\0') {
        return CONVERTION_ERROR;
    }
    if (x >= LONG_MAX || x <= LONG_MIN) {
        return CONVERTION_ERROR;
    }
    *answer = (long)x;
    return NO_ERRORS;
}

errorCode convertToInt(const char* num, int *answer) {
    if (num == NULL || answer == NULL) {
        return CONVERTION_ERROR;
    }
    char buffer[128];
    strncpy(buffer, num, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
    
    clean_input_string(buffer);
    
    if (buffer[0] == '\0') {
        return CONVERTION_ERROR;
    }
    char *end;
    long x = strtol(buffer, &end, 10);
    if (*end != '\0') {
        return CONVERTION_ERROR;
    }
    if (x >= INT_MAX || x <= INT_MIN) {
        return CONVERTION_ERROR;
    }
    *answer = (int)x;
    return NO_ERRORS;
}

errorCode convertToDouble(const char* num, double *answer) {
    if (num == NULL || answer == NULL) {
        return CONVERTION_ERROR;
    }
    char buffer[128];
    strncpy(buffer, num, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
    
    clean_input_string(buffer);
    
    if (buffer[0] == '\0') {
        return CONVERTION_ERROR;
    }
    char *end;
    double x = strtod(buffer, &end);
    if (*end != '\0' || x == HUGE_VAL || x == -HUGE_VAL) {
        return CONVERTION_ERROR;
    }
    *answer = x;
    return NO_ERRORS;
}

void clean_input_string(char *buffer) {
    char *newline = strchr(buffer, '\n');
    if (newline) {
        *newline = '\0';
    }
    newline = strchr(buffer, '\r');
    if (newline) {
        *newline = '\0';
    }    
    char *start = buffer;
    while (isspace((unsigned char)*start)) {
        start++;
    }
    if (start != buffer) {
        size_t len = strlen(start);
        memmove(buffer, start, len + 1);
    }
    char *end = buffer + strlen(buffer) - 1;
    while (end >= buffer && isspace((unsigned char)*end)) {
        *end = '\0';
        end--;
    }
}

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
    free(list);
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
        printf("Индекс вне диапазона.\n");
        return NULL;
    }
    Node *cur;
    size_t i;
    if (index < list->size / 2) {
        cur = list->head;
        for (i = 0; i < index; i++) {
            cur = cur->next;
        }
    } else {
        cur = list->tail;
        for (i = list->size - 1; i > index; i--) {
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
        printf("Индекс вне диапазона.\n");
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
        for (i = 0; i < index; i++) {
            cur = cur->next;
        }
    } else {
        cur = list->tail;
        for (i = list->size - 1; i > index; i--) {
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
        printf("Индекс вне диапазона.\n");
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
        for (i = 0; i < index; i++) {
            cur = cur->next;
        }
    } else {
        cur = list->tail;
        for (i = list->size - 1; i > index; i--) {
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

errorCode load_from_file(const char *path, LinkedList *list) {
    if (path == NULL || list == NULL) {
        return INPUT_ERROR;
    }
    FILE *f = fopen(path, "r");
    if (f == NULL) {
        return FILE_ERROR;
    }
    erase_list(list);
    char line[512];
    int line_num = 0;
    int successfully_loaded_records = 0;

    while (fgets(line, sizeof(line), f)) {
        line_num++;
        char *newline_ptr = strchr(line, '\n');
        if (newline_ptr != NULL) {
            *newline_ptr = '\0';
        }
        if (line[0] == '\0') {
            continue;
        }
        char id_string[32];
        char surname[128];
        char name[128];
        char patronymic[128];
        char gender_string[8];
        char income_string[64];
        int day, month, year;
        int fields_read = sscanf(line, "%31s %127s %127s %127s %d %d %d %7s %63s", 
                                id_string, surname, name, patronymic, 
                                &day, &month, &year, gender_string, income_string);
        
        if (fields_read < 9) {
            printf("Неверный формат данных.\n");
            continue;
        }
        long id_long;
        errorCode id_conversion_result = convertToLong(id_string, &id_long);
        if (id_conversion_result != NO_ERRORS) {
            printf("Ошибка данных.\n");
            continue;
        }
        double income_double;
        errorCode income_conversion_result = convertToDouble(income_string, &income_double);
        if (income_conversion_result != NO_ERRORS) {
            printf("Ошибка данных.\n");
            continue;
        }
        Liver current_liver;
        current_liver.id = (int)id_long;
        if (strcmp(patronymic, "-") == 0) {
            patronymic[0] = '\0';
        }
        strncpy(current_liver.surname, surname, MAX_STR - 1);
        current_liver.surname[MAX_STR - 1] = '\0';
        
        strncpy(current_liver.name, name, MAX_STR - 1);
        current_liver.name[MAX_STR - 1] = '\0';
        
        strncpy(current_liver.patronymic, patronymic, MAX_STR - 1);
        current_liver.patronymic[MAX_STR - 1] = '\0';

        current_liver.day = day;
        current_liver.month = month;
        current_liver.year = year;
        current_liver.gender = gender_string[0];
        current_liver.income = income_double;

        if (current_liver.id < 0) {
            printf("Ошибка данных.\n");
            continue;
        }
        if (!is_alpha_latin(current_liver.surname)) {
            printf("Ошибка данных.\n");
            continue;
        }
        if (!is_alpha_latin(current_liver.name)) {
            printf("Ошибка данных.\n");
            continue;
        }
        if (!is_alpha_latin_or_empty(current_liver.patronymic)) {
            printf("Ошибка данных.\n");
            continue;
        }
        if (!valid_date(current_liver.day, current_liver.month, current_liver.year)) {
            printf("Ошибка данных.\n");
            continue;
        }
        if (!valid_gender(current_liver.gender)) {
            printf("Ошибка данных.\n");
            continue;
        }
        if (current_liver.income < 0.0) {
            printf("Ошибка данных.\n");
            continue;
        }
        if (!id_unique(list, current_liver.id)) {
            printf("Ошибка данных.\n");
            continue;
        }
        insert_by_age(list, current_liver);
        successfully_loaded_records++;
    }
    fclose(f);
    if (successfully_loaded_records == 0) {
        printf("Нет корректных записей.\n");
        return INPUT_ERROR;
    }
    return NO_ERRORS;
}

int save_to_file(const char *path, const LinkedList *list) {
    FILE *f = fopen(path, "w");
    if (f == NULL) {
        return 0;
    }
    Node *cur = list->head;
    while (cur) {
        const Liver *p = &cur->data;
        if (strlen(p->patronymic) > 0) {
            fprintf(f, "%d %s %s %s %d %d %d %c %.2f\n",
                p->id, p->surname, p->name, p->patronymic, p->day, p->month, p->year, p->gender, p->income);
        } else {
            fprintf(f, "%d %s %s - %d %d %d %c %.2f\n",
                p->id, p->surname, p->name, p->day, p->month, p->year, p->gender, p->income);
        }
        cur = cur->next;
    }
    fclose(f);
    return 1;
}

errorCode undo_init(UndoStack *s) {
    if (s == NULL) {
        return CONVERTION_ERROR;
    }
    s->arr = NULL;
    s->size = 0;
    s->cap = 0;
    return NO_ERRORS;
}

errorCode undo_free(UndoStack *s) {
    if (s == NULL) {
        return INPUT_ERROR;
    }
    for (size_t i = 0; i < s->size; ++i) {
        erase_list(&s->arr[i]);
    }
    free(s->arr);
    s->arr = NULL;
    s->size = 0;
    s->cap = 0;
    
    return NO_ERRORS;
}

errorCode undo_push(UndoStack *s, const LinkedList *lst) {
    if (s == NULL || lst == NULL) {
        return INPUT_ERROR;
    }
    if (s->size == s->cap) {
        size_t new_capacity;
        if (s->cap == 0) {
            new_capacity = 4;
        } else {
            new_capacity = s->cap * 2;
        }
        LinkedList *temp_array = realloc(s->arr, new_capacity * sizeof(LinkedList));
        if (temp_array == NULL) {
            printf("Ошибка выделения памяти.\n");
            return CONVERTION_ERROR;
        }
        s->arr = temp_array;
        s->cap = new_capacity;
    }
    LinkedList list_copy = copy_list(lst);
    s->arr[s->size] = list_copy;
    s->size++;
    
    return NO_ERRORS;
}

errorCode undo_pop(UndoStack *s) {
    if (s == NULL) {
        return INPUT_ERROR;
    }
    if (s->size == 0) {
        return NO_ERRORS;
    }
    delete_list(&s->arr[s->size - 1]);
    s->size--;
    
    return NO_ERRORS;
}

LinkedList undo_top(const UndoStack *s) {
    if (s == NULL || s->size == 0) {
        return create_list();
    }
    LinkedList top_copy = copy_list(&s->arr[s->size - 1]);
    return top_copy;
}

void print_all(const LinkedList *list) {
    if (list == NULL) {
        return;
    }
    if (list->size == 0) {
        printf("Список пуст.\n");
        return;
    }
    printf("Текущий список:\n");
    Node *current_node = list->head;
    size_t record_number = 1;
    while (current_node != NULL) {
        printf("%zu. ", record_number);
        print_liver(&current_node->data);
        current_node = current_node->next;
        record_number++;
    }
}

void find_by_id(const LinkedList *list, int id) {
    if (list == NULL) {
        return;
    }
    Node *current_node = list->head;
    int found = 0;
    while (current_node != NULL) {
        if (current_node->data.id == id) {
            printf("Найден житель с id=%d:\n", id);
            print_liver(&current_node->data);
            found = 1;
            break;
        }
        current_node = current_node->next;
    }
    if (!found) {
        printf("Не найден житель с id=%d\n", id);
    }
}

void find_by_surname(const LinkedList *list, const char *surname) {
    if (list == NULL || surname == NULL) {
        return;
    }
    Node *current_node = list->head;
    int found_count = 0;
    while (current_node != NULL) {
        if (strcasecmp(current_node->data.surname, surname) == 0) {
            found_count++;
            printf("%d. ", found_count);
            print_liver(&current_node->data);
        }
        current_node = current_node->next;
    }
    if (found_count == 0) {
        printf("Не найдено записей по фамилии '%s'\n", surname);
    } else {
        printf("Всего найдено: %d записей.\n", found_count);
    }
}

errorCode read_liver_from_input(Liver *liver, LinkedList *list, int check_unique_id) {
    if (liver == NULL || list == NULL) {
        return INPUT_ERROR;
    }
    char input_buffer[MAX_STR];

    printf("ID (неотрицательное целое число): ");
    if (!fgets(input_buffer, sizeof(input_buffer), stdin)) {
        return INPUT_ERROR;
    }
    int input_id;
    errorCode id_conversion_result = convertToInt(input_buffer, &input_id);
    if (id_conversion_result != NO_ERRORS) {
        return INPUT_ERROR;
    }
    if (input_id < 0) {
        printf("ID должен быть неотрицательным числом\n");
        return INPUT_ERROR;
    }
    if (check_unique_id && !id_unique(list, input_id)) {
        printf("ID %d уже существует в списке.\n", input_id);
        return INPUT_ERROR;
    }
    liver->id = input_id;
    printf("Фамилия (только латинские буквы, непустая строка): ");
    if (!fgets(input_buffer, sizeof(input_buffer), stdin)) {
        return INPUT_ERROR;
    }
    input_buffer[strcspn(input_buffer, "\r\n")] = '\0';
    if (!is_alpha_latin(input_buffer)) {
        printf("Фамилия содержит недопустимые символы.\n");
        return INPUT_ERROR;
    }
    strncpy(liver->surname, input_buffer, MAX_STR - 1);
    liver->surname[MAX_STR - 1] = '\0';
    printf("Имя (только латинские буквы, непустая строка): ");
    if (!fgets(input_buffer, sizeof(input_buffer), stdin)) {
        return INPUT_ERROR;
    }
    input_buffer[strcspn(input_buffer, "\r\n")] = '\0';
    if (!is_alpha_latin(input_buffer)) {
        printf("Имя содержит недопустимые символы.\n");
        return INPUT_ERROR;
    }
    strncpy(liver->name, input_buffer, MAX_STR - 1);
    liver->name[MAX_STR - 1] = '\0';
    printf("Отчество (только латинские буквы, может быть пустым): ");
    if (!fgets(input_buffer, sizeof(input_buffer), stdin)) {
        return INPUT_ERROR;
    }
    input_buffer[strcspn(input_buffer, "\r\n")] = '\0';
    if (!is_alpha_latin_or_empty(input_buffer)) {
        printf("Отчество содержит недопустимые символы.\n");
        return INPUT_ERROR;
    }
    strncpy(liver->patronymic, input_buffer, MAX_STR - 1);
    liver->patronymic[MAX_STR - 1] = '\0';
    printf("Дата рождения (день месяц год через пробел): ");
    if (!fgets(input_buffer, sizeof(input_buffer), stdin)) {
        return INPUT_ERROR;
    }
    int day, month, year;
    int date_fields_read = sscanf(input_buffer, "%d %d %d", &day, &month, &year);
    if (date_fields_read != 3) {
        printf("Неверный формат даты.\n");
        return INPUT_ERROR;
    }
    if (!valid_date(day, month, year)) {
        printf("Некорректная дата.\n");
        return INPUT_ERROR;
    }
    liver->day = day;
    liver->month = month;
    liver->year = year;
    printf("Пол (M - мужской, W - женский): ");
    if (!fgets(input_buffer, sizeof(input_buffer), stdin)) {
        return INPUT_ERROR;
    }
    char gender_char;
    int gender_fields_read = sscanf(input_buffer, " %c", &gender_char);
    if (gender_fields_read != 1) {
        printf("Неверный формат пола.\n");
        return INPUT_ERROR;
    } 
    if (!valid_gender(gender_char)) {
        printf("Пол должен быть 'M' или 'W'.\n");
        return INPUT_ERROR;
    }
    liver->gender = gender_char;
    printf("Средний доход за месяц (неотрицательное число): ");
    if (!fgets(input_buffer, sizeof(input_buffer), stdin)) {
        return INPUT_ERROR;
    }
    double income_value;
    errorCode income_conversion_result = convertToDouble(input_buffer, &income_value);
    if (income_conversion_result != NO_ERRORS) {
        printf("Неверный формат дохода.\n");
        return INPUT_ERROR;
    }
    if (income_value < 0.0) {
        printf("Доход не может быть отрицательным.\n");
        return CONVERTION_ERROR;
    }
    liver->income = income_value;
    
    return NO_ERRORS;
}