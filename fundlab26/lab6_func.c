#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include "lab6.h"


int nameCheck(char n[]) {
    int namelen = strlen(n);
    for (int i = 0; i < namelen; i++) {
        if (!(n[i] <= 'Z' && n[i] >= 'A') && !(n[i] <= 'z' && n[i] >= 'a')) {
            return 0;
        }
    }
    return 1;
}

errorCode convert(const char* num, unsigned int *answer) {
    if (num == NULL || answer == NULL) {
        return CONVERTION_ERROR;
    }
    char *end;
    long x = strtol(num, &end, 10);
    if (*end != '\0') {
        return CONVERTION_ERROR;
    }
    if (x >= UINT_MAX || x < 0) {
        return CONVERTION_ERROR;
    }
    *answer = (unsigned int)x;
    return NO_ERRORS;
}

errorCode freeMemory(Student* student) {
    if (student == NULL) {
        return MEMORY_ERROR;
    }
    free(student->marks);
    free(student->group);
    free(student->surname);
    free(student->name);

    student->marks = NULL;
    student->group = NULL;
    student->surname = NULL;
    student->name = NULL;

    return NO_ERRORS;
}

errorCode printStudent(Student* student) {
    printf("Студент: %u %s %s %s Оценки: ", 
           student->id, student->name, student->surname, student->group);
    for (int j = 0; j < 5; j++) {
        if (student->marks[j] >= 'A' && student->marks[j] <= 'Z') {
            printf("%c ", student->marks[j]);
        } else if (student->marks[j] >= 'a' && student->marks[j] <= 'z') {
            printf("%c ", student->marks[j]);
        } else {
            printf("%u ", student->marks[j]);
        }
    }
    printf("\n");
    return NO_ERRORS;
}

errorCode printMarksForFile(FILE* file, const unsigned char* marks, int count) {
    for (int j = 0; j < count; j++) {
        if (marks[j] >= 'A' && marks[j] <= 'Z') {
            fprintf(file, "%c ", marks[j]);
        } else if (marks[j] >= 'a' && marks[j] <= 'z') {
            fprintf(file, "%c ", marks[j]);
        } else {
            fprintf(file, "%u ", marks[j]);
        }
    }
    return NO_ERRORS;
}

errorCode findStudentById(Student* allstudents, unsigned int search, int count) {
    if (allstudents == NULL || count <= 0) {
        return INPUT_ERROR;
    }
    int ok = 0;
    for (int i = 0; i < count; i++) {
        if (allstudents[i].id == search) {
            printStudent(&allstudents[i]);
            ok = 1;
        }
    }
    if (!ok) {
        return INPUT_ERROR;
    }
    return NO_ERRORS;
}

errorCode findStudentBySurname(Student* allstudents, char searchsurname[], int count) {
    if (allstudents == NULL || count <= 0) {
        return INPUT_ERROR;
    }
    int ok = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(allstudents[i].surname, searchsurname) == 0) {
            printStudent(&allstudents[i]);
            ok = 1;
        }
    }
    if (!ok) {
        return INPUT_ERROR;
    }
    return NO_ERRORS;
}

errorCode findStudentByName(Student* allstudents, char searchname[], int count) {
    if (allstudents == NULL || count <= 0) {
        return INPUT_ERROR;
    }
    int ok = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(allstudents[i].name, searchname) == 0) {
            printStudent(&allstudents[i]);
            ok = 1;
        }
    }
    if (!ok) {
        return INPUT_ERROR;
    }
    return NO_ERRORS;
}

errorCode findStudentByGroup(Student* allstudents, char searchgroup[], int count) {
    if (allstudents == NULL || count <= 0) {
        return INPUT_ERROR;
    }
    int ok = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(allstudents[i].group, searchgroup) == 0) {
            printStudent(&allstudents[i]);
            ok = 1;
        }
    }
    if (!ok) {
        return INPUT_ERROR;
    }
    return NO_ERRORS;
}

int compareById(const void* x, const void* y) {
    const Student* studentX = (const Student*)x;
    const Student* studentY = (const Student*)y;
    
    if (studentX->id < studentY->id) {
        return -1;
    }
    if (studentX->id > studentY->id) {
        return 1;
    }
    return 0;
}

int compareBySurname(const void* x, const void* y) {
    const Student* studentX = (const Student*)x;
    const Student* studentY = (const Student*)y;
    
    return strcmp(studentX->surname, studentY->surname);
}

int compareByName(const void* x, const void* y) {
    const Student* studentX = (const Student*)x;
    const Student* studentY = (const Student*)y;
    
    return strcmp(studentX->name, studentY->name);
}

int compareByGroup(const void* x, const void* y) {
    const Student* studentX = (const Student*)x;
    const Student* studentY = (const Student*)y;
    
    return strcmp(studentX->group, studentY->group);
}

float getAverage(const unsigned char* marks, int count) {
    if (marks == NULL || count <= 0) {
        return 0.0f;
    }
    int sum = 0;
    for (int i = 0; i < count; i++) {
        sum += marks[i];
    }
    return (float)sum / count;
}

errorCode findStudentByIdAndWrite(Student* allstudents, unsigned int searchid, int count, FILE* file) {
    if (allstudents == NULL || count <= 0) {
        return INPUT_ERROR;
    }
    int ok = 0;
    for (int i = 0; i < count; i++) {
        if (allstudents[i].id == searchid) {
            float average = getAverage(allstudents[i].marks, 5);
            fprintf(file, "%s %s %s ", allstudents[i].name, allstudents[i].surname, allstudents[i].group);
            printMarksForFile(file, allstudents[i].marks, 5);
            fprintf(file, "%f\n", average);
            ok = 1;
        }
    }
    if (!ok) {
        return INPUT_ERROR;
    }
    return NO_ERRORS;
}

int isLetterGrade(const char* mark) {
    if (mark == NULL || strlen(mark) == 0) {
        return 0;
    }
    unsigned int num_result;
    if (convert(mark, &num_result) == NO_ERRORS) {
        return 0;
    }
    if (strlen(mark) == 1 && ((mark[0] >= 'A' && mark[0] <= 'Z') || (mark[0] >= 'a' && mark[0] <= 'z'))) {
        return 1;
    }
    return 0;
}

float getOverallAverage(Student* allstudents, int count) {
    if (allstudents == NULL || count <= 0) {
        return 0.0f;
    }
    int allmarks = 0;
    int total = 0;
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < 5; j++) {
            allmarks += allstudents[i].marks[j];
        }
        total += 5;
    }
    float average = (float)allmarks / total;
    return average;
}

errorCode eminentStudents(Student* allstudents, int count, FILE* file) {
    if (allstudents == NULL || count <= 0) {
        return INPUT_ERROR;
    }
    int ok = 0;
    float overallaverage = getOverallAverage(allstudents, count);
    for (int i = 0; i < count; i++) {
        float average = getAverage(allstudents[i].marks, 5);
        if (average > overallaverage) {
            fprintf(file, "%s %s %s ", allstudents[i].name, allstudents[i].surname, allstudents[i].group);
            printMarksForFile(file, allstudents[i].marks, 5);
            fprintf(file, "%f\n", average);
            ok = 1;
        }
    }
    if (!ok) {
        return INPUT_ERROR;
    }
    return NO_ERRORS;
}