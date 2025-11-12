#ifndef LAB1_H
#define LAB1_H

typedef enum errors {
    NO_ERRORS = 0,
    INPUT_ERROR = 1,
    MEMORY_ERROR = 2,
    CONVERTION_ERROR = 3
}errorCode;

errorCode convertToSystem(unsigned int num, unsigned int r);

#endif