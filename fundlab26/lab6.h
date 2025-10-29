#ifndef LAB6_H
#define LAB6_H
#include <stdio.h>


typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = -1,
    MEMORY_ERROR = -2,
    CONVERTION_ERROR = -3,
    FILE_ERROR = -4
}errorCode;

typedef struct s{
    unsigned int id;
    char *name;
    char *surname;
    char *group;
    unsigned char *marks;
} Student;

typedef errorCode(*operation)(int, int, int*);

int nameCheck(char n[]);
errorCode freeMemory(Student* student);
errorCode convert(const char* num, unsigned int *answer);
errorCode printStudent(Student* student);
errorCode findStudentById(Student* allstudents, unsigned int search, int count);
errorCode findStudentBySurname(Student* allstudents, char searchsurname[], int count);
errorCode findStudentByName(Student* allstudents, char searchname[], int count);
errorCode findStudentByGroup(Student* allstudents, char searchgroup[], int count);
int compareById(const void* x, const void* y);
int compareBySurname(const void* x, const void* y);
int compareByName(const void* x, const void* y);
int compareByGroup(const void* x, const void* y);
float getAverage(const unsigned char* marks, int count);
errorCode findStudentByIdAndWrite(Student* allstudents, unsigned int searchid, int count, FILE* file);
float getOverallAverage(Student* allstudents, int count);
errorCode eminentStudents(Student* allstudents, int count, FILE* file);
int isLetterGrade(const char* mark);

#endif