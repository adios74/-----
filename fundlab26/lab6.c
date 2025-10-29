#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "lab6.h"

int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("Неправильное количество аргументов.\n");
        return INPUT_ERROR;
    }
    FILE* file1 = fopen(argv[1], "r");
    if (file1 == NULL) {
        printf("Ошибка открытия входного файла.\n");
        return FILE_ERROR;
    }
    
    int count = 0;
    Student* allstudents = NULL;
    int errorcode = NO_ERRORS;
    
    while (1) {
        Student* temporary = realloc(allstudents, sizeof(Student) * (count + 1));
        if (temporary == NULL) {
            printf("Ошибка выделения памяти.\n");
            errorcode = MEMORY_ERROR;
            break;
        }
        allstudents = temporary;
        Student* newstudent = &allstudents[count];
        
        newstudent->name = NULL;
        newstudent->surname = NULL;
        newstudent->group = NULL;
        newstudent->marks = NULL;

        unsigned int id;
        char name[BUFSIZ];
        char surname[BUFSIZ];
        char group[BUFSIZ];

        char idbuf[BUFSIZ];
        if (fscanf(file1, "%s", idbuf) != 1) {
            if (feof(file1)) {
                errorcode = NO_ERRORS;
            } else {
                errorcode = INPUT_ERROR;
            }
            freeMemory(newstudent);
            break;
        }
        if (convert(idbuf, &id) != NO_ERRORS) {
            printf("Некорректное значение ID.\n");
            freeMemory(newstudent);
            errorcode = INPUT_ERROR;
            break;
        }
        newstudent->id = id;

        if (fscanf(file1, "%s", name) != 1) {
            printf("Некорректные данные о студенте: имя.\n");
            errorcode = INPUT_ERROR;
            freeMemory(newstudent);
            break;
        }
        if (!nameCheck(name)) {
            printf("Имя студента должно состоять только из латинских букв.\n");
            errorcode = INPUT_ERROR;
            freeMemory(newstudent);
            break;
        }
        newstudent->name = (char*)malloc(1 + strlen(name));
        if (newstudent->name == NULL) {
            printf("Ошибка выделения памяти.\n");
            errorcode = MEMORY_ERROR;
            freeMemory(newstudent);
            break;
        } 
        strcpy(newstudent->name, name);

        if (fscanf(file1, "%s", surname) != 1) {
            printf("Некорректные данные о студенте: фамилия.\n");
            errorcode = INPUT_ERROR;
            freeMemory(newstudent);
            break;
        }
        if (!nameCheck(surname)) {
            printf("Фамилия студента должна состоять только из латинских букв.\n");
            errorcode = INPUT_ERROR;
            freeMemory(newstudent);
            break;
        }
        newstudent->surname = (char*)malloc(1 + strlen(surname));
        if (newstudent->surname == NULL) {
            printf("Ошибка выделения памяти.\n");
            errorcode = MEMORY_ERROR;
            freeMemory(newstudent);
            break;
        }
        strcpy(newstudent->surname, surname);

        if (fscanf(file1, "%s", group) != 1) {
            printf("Некорректные данные о студенте: группа.\n");
            errorcode = INPUT_ERROR;
            freeMemory(newstudent);
            break;
        }
        newstudent->group = (char*)malloc(1 + strlen(group));
        if (newstudent->group == NULL) {
            printf("Ошибка выделения памяти.\n");
            errorcode = MEMORY_ERROR;
            freeMemory(newstudent);
            break;
        } 
        strcpy(newstudent->group, group);

        char mark1[10], mark2[10], mark3[10], mark4[10], mark5[10];
        if (fscanf(file1, "%9s %9s %9s %9s %9s", mark1, mark2, mark3, mark4, mark5) != 5) {
            printf("Некорректные данные о студенте: оценки.\n");
            errorcode = INPUT_ERROR;
            freeMemory(newstudent);
            break;
        }

        newstudent->marks = (unsigned char*)malloc(5 * sizeof(unsigned char));
        if (newstudent->marks == NULL) {
            printf("Ошибка выделения памяти.\n");
            errorcode = MEMORY_ERROR;
            freeMemory(newstudent);
            break;
        }

        char* marks_str[5] = {mark1, mark2, mark3, mark4, mark5};
        for (int i = 0; i < 5; i++) {
            if (isLetterGrade(marks_str[i])) {
                newstudent->marks[i] = (unsigned char)marks_str[i][0];
            } else {
                unsigned int num_mark;
                if (convert(marks_str[i], &num_mark) != NO_ERRORS) {
                    printf("Некорректные данные о студенте: оценки.\n");
                    errorcode = INPUT_ERROR;
                    freeMemory(newstudent);
                    break;
                }
                newstudent->marks[i] = (unsigned char)num_mark;
            }
        }
        count++;    
    }
    if (errorcode != NO_ERRORS) {
        for (int i = 0; i < count; i++) {
        freeMemory(&allstudents[i]);
        }
        free(allstudents);

        fclose(file1);
        return errorcode;
    }

    int running = 1;
    while (running) {
        printf("====================================\n");
        printf("1) Поиск студентов по ID\n");
        printf("2) Поиск студентов по фамилии\n");
        printf("3) Поиск студентов по имени\n");
        printf("4) Поиск студентов по группе\n");
        printf("5) Сортировка студентов по ID\n");
        printf("6) Сортировка студентов по фамилии\n");
        printf("7) Сортировка студентов по имени\n");
        printf("8) Сортировка студентов по группе\n");
        printf("9) Поиск студента по ID и вывод в файл\n");
        printf("10) Запись в файл студентов с оценками за экзамен выше среднего\n");
        printf("0) Выход\n");
        printf("====================================\n");

        printf("Введите номер действия: ");
        
        char input[12];
        if (fgets(input, sizeof(input), stdin) != NULL) {
            input[strcspn(input, "\n")] = '\0';
            unsigned int choice;
            if (convert(input, &choice) != NO_ERRORS) {
                printf("Некорректный ввод.\n");
                continue;
            }
            FILE *file2;
            switch(choice) {
                case 1:
                    printf("Введите ID для поиска студентов:    ");
                    char searchid[BUFSIZ];
                    if (fgets(searchid, sizeof(searchid), stdin) == NULL) {
                        printf("Неккоректное значение ID.\n");
                        break;
                    }
                    searchid[strcspn(searchid, "\n")] = '\0';
                    unsigned int search;
                    if (convert(searchid, &search) != NO_ERRORS) {
                        printf("Некорректное значение ID.\n");
                        break;
                    }
                    if (findStudentById(allstudents, search, count) != NO_ERRORS) {
                        printf("\nНет студентов с таким ID.\n");
                        break;
                    }
                    break;

                case 2:
                    printf("Введите фамилию для поиска студентов:   ");
                    char searchsurname[BUFSIZ];
                    if (fgets(searchsurname, sizeof(searchsurname), stdin) == NULL) {
                        printf("Некорректная фамилия.\n");
                        break;
                    }
                    searchsurname[strcspn(searchsurname, "\n")] = '\0';
                    if (findStudentBySurname(allstudents, searchsurname, count) != NO_ERRORS) {
                        printf("Нет студентов с такой фамилией.\n");
                        break;
                    }
                    break;

                case 3:
                    printf("Введите имя для поиска студентов:   ");
                    char searchname[BUFSIZ];
                    if (fgets(searchname, sizeof(searchname), stdin) == NULL) {
                        printf("Некорректное имя.\n");
                        break;
                    }
                    searchname[strcspn(searchname, "\n")] = '\0';
                    if (findStudentByName(allstudents, searchname, count) != NO_ERRORS) {
                        printf("Нет студентов с таким именем.\n");
                        break;
                    }
                    break;

                case 4:
                    printf("Введите группу для поиска студентов:   ");
                    char searchgroup[BUFSIZ];
                    if (fgets(searchgroup, sizeof(searchgroup), stdin) == NULL) {
                        printf("Некорректная группа.\n");
                        break;
                    }
                    searchgroup[strcspn(searchgroup, "\n")] = '\0';
                    if (findStudentByGroup(allstudents, searchgroup, count) != NO_ERRORS) {
                        printf("Нет студентов из такой группы.\n");
                        break;
                    }
                    break;

                case 5:
                    qsort(allstudents, count, sizeof(Student), compareById);
                    printf("Студенты отсортированы по ID.\n");
                    
                    for (int i = 0; i < count; i++) {
                        printStudent(&allstudents[i]);
                    }
                    break;

                case 6:
                    qsort(allstudents, count, sizeof(Student), compareBySurname);
                    printf("Студенты отсортированы по фамилии.\n");
                    
                    for (int i = 0; i < count; i++) {
                        printStudent(&allstudents[i]);
                    }
                    break;

                case 7:
                    qsort(allstudents, count, sizeof(Student), compareByName);
                    printf("Студенты отсортированы по имени.\n");
                    
                    for (int i = 0; i < count; i++) {
                        printStudent(&allstudents[i]);
                    }
                    break;

                case 8:
                    qsort(allstudents, count, sizeof(Student), compareByGroup);
                    printf("Студенты отсортированы по группе.\n");
                    
                    for (int i = 0; i < count; i++) {
                        printStudent(&allstudents[i]);
                    }
                    break;

                case 9:
                    file2 = fopen(argv[2], "a");
                    if (file2 == NULL) {
                        printf("Ошибка открытия трассировочного файла.\n");
                        break;
                    }
                    printf("Введите ID для поиска студентов:    ");
                        char inputid[BUFSIZ];
                    if (fgets(inputid, sizeof(inputid), stdin) == NULL) {
                        printf("Некорректное значение ID.\n");
                        fclose(file2);
                        break;
                    }
                    inputid[strcspn(inputid, "\n")] = '\0';
                    unsigned int find;
                    if (convert(inputid, &find) != NO_ERRORS) {
                        printf("Некорректное значение ID.\n");
                        fclose(file2);
                        break;
                    }
                    if (findStudentByIdAndWrite(allstudents, find, count, file2) != NO_ERRORS) {
                        printf("Студенты не были найдены.\n");
                        fclose(file2);
                        break;
                    }
                    printf("Результаты записаны в файл.\n");
                    fclose(file2);
                    break;

                case 10: 
                    file2 = fopen(argv[2], "a");
                    if (file2 == NULL) {
                        printf("Ошибка открытия трассировочного файла.\n");
                        break;
                    }
                    if (eminentStudents(allstudents, count, file2) != NO_ERRORS) {
                        printf("Студенты не были найдены.\n");
                        fclose(file2);
                        break;
                    }
                    printf("Результаты записаны в файл.\n");
                    fclose(file2);
                    break;

                case 0:
                    running = 0;
                    break;
                default:
                    printf("Действия с таким номером нет.\n");
                    break;
            }
        }
    }
    for (int i = 0; i < count; i++) {
        freeMemory(&allstudents[i]);
    }
    free(allstudents);

    fclose(file1);
    return NO_ERRORS;
}