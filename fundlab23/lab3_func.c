#include <stdio.h>
#include <limits.h>
#include <stdint.h>
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>
#include "lab3.h"





errorCode convert(const char* num, int *answer, int system) {
    if (num == NULL || answer == NULL) {
        return INPUT_ERROR;
    }
    char *end;
    long x = strtol(num, &end, system);
    if (*end != '\0') {
        return INPUT_ERROR;
    }
    if (x >= INT_MAX || x <= INT_MIN) {
        return INPUT_ERROR;
    }
    *answer = (int)x;
    return NO_ERRORS;
}

char* toRoman(const int num) {
    static char result[BUFSIZ] = {0};
    char *ptr = result;

    result[0] = '\0';
    
    if (num >= 4000 || num <= 0) {
        strcpy(result, "error: number not between 1 and 3999");
        return result;
    }
    if (((num % 10000) / 1000 >= 1) && ((num % 10000) / 1000 <= 3)) {
        for (int i = 0; i < ((num % 10000) / 1000); i++) {
            *ptr++ = 'M';
        }
    }
    int hundreds = (num % 1000) / 100;
    if (hundreds >= 1 && hundreds <= 3) {
        for (int i = 0; i < hundreds; i++) {
            *ptr++ = 'C';
        }
    } else if (hundreds == 4) {
        *ptr++ = 'C';
        *ptr++ = 'D';
    } else if (hundreds >= 5 && hundreds <= 8) {
        *ptr++ = 'D';
        for (int i = 0; i < hundreds - 5; i++) {
            *ptr++ = 'C';
        }
    } else if (hundreds == 9) {
        *ptr++ = 'C';
        *ptr++ = 'M';
    }
    int tens = (num % 100) / 10;
    if (tens >= 1 && tens <= 3) {
        for (int i = 0; i < tens; i++) {
            *ptr++ = 'X';
        }
    } else if (tens == 4) {
        *ptr++ = 'X';
        *ptr++ = 'L';
    } else if (tens >= 5 && tens <= 8) {
        *ptr++ = 'L';
        for (int i = 0; i < tens - 5; i++) {
            *ptr++ = 'X';
        }
    } else if (tens == 9) {
        *ptr++ = 'X';
        *ptr++ = 'C';
    }
    int units = num % 10;
    if (units >= 1 && units <= 3) {
        for (int i = 0; i < units; i++) {
            *ptr++ = 'I';
        }
    } else if (units == 4) {
        *ptr++ = 'I';
        *ptr++ = 'V';
    } else if (units == 5) {
        *ptr++ = 'V';
    } else if (units >= 6 && units <= 8) {
        *ptr++ = 'V';
        for (int i = 0; i < units - 5; i++) {
            *ptr++ = 'I';
        }
    } else if (units == 9) {
        *ptr++ = 'I';
        *ptr++ = 'X';
    }
    *ptr = '\0';
    
    return result;
}

char *convertToSystem(int num, int system, char result[], int upper) {
    char invert_result[BUFSIZ];
    int a;
    int idx = 0;
    int sign = 0; 
    unsigned int n;
    if (num == 0) {
        result[0] = '0';
        result[1] = '\0';
        return result;
    }
    if (num < 0) {
        sign = 1;
        n = (unsigned int)(-num);
    } else {
        n = num;
    }
    while (n != 0) {
        a = n % system;
        if (a < 10) {
            invert_result[idx] = (char) ('0' + a);
            idx++;
        } else {
            if (upper) {
                invert_result[idx] = (char) ('A' + (a - 10));
                idx++; 
            } else {
                invert_result[idx] = (char) ('a' + (a - 10));
                idx++;
            }    
        }
        n = n / system;
    }
    int new_idx = 0;
    if (sign) {
        result[new_idx] = '-';
        new_idx++;
    }
    invert_result[idx] = '\0';
    for (int i = idx - 1; i >= 0; i--) {
        result[new_idx] = invert_result[i];
        new_idx++;
    }
    result[new_idx] = '\0';
    return result;

}

int power(const int x, const int y) {
    if (y == 0) {
        return 1;
    } 
    if (x == 0) {
        return 0;
    }
    int answer = 1;
    for (int i = 1; i <= y; i++) {
        if (answer > INT_MAX / x) {
            return MEMORY_ERROR;
        }
        answer *= x;
    } 
    return answer;
}

errorCode convertFromSystem(char *num, int system, int upper, int *result) {
    if (num == NULL || result == NULL) {
        return INPUT_ERROR;
    }
    int sign = 0;
    long long result1 = 0;
    int start = 0;
    if (num[0] == '-') {
        sign = 1;
        start = 1;
    }
    int len = strlen(num);
    if (len == start) {
        return INPUT_ERROR;
    }
    for (int i = start; i < len; i++) {
        int digit;
        if (num[i] >= '0' && num[i] <= '9') {
            digit = num[i] - '0';
        } else if (num[i] >= 'a' && num[i] <= 'z' && !upper) {
            digit = num[i] - 'a' + 10;
        } else if (num[i] >= 'A' && num[i] <= 'Z' && upper) {
            digit = num[i] - 'A' + 10;
        } else {
            return INPUT_ERROR;
        }
        if (digit >= system) {
            return INPUT_ERROR;
        }
        result1 = result1 * system + digit;
        if (result1 > INT_MAX) {
            return INPUT_ERROR;
        }
    }
    if (sign) {
        result1 *= -1;
        if (result1 < INT_MIN) {
            return INPUT_ERROR;
        }
    }
    *result = (int)result1;
    return NO_ERRORS;
}

errorCode numToStr(int num, char* str, int system, int upper) {
    char buffer[BUFSIZ];
    int idx = 0;
    int sign = 0;
    unsigned int n;

    if (num < 0) {
        if (system == 10) {
            sign = 1;
            n = -num;
        } else {
            n = (unsigned int)num;
        }
    } else {
        n = num;
    }

    if (n == 0) {
        buffer[idx] = '0';
        idx++;
    } else {
        while (n != 0) {
            int digit = n % system;
            if (digit < 10) {
                buffer[idx] = digit + '0';
                idx++;
            } else {
                if (!upper) {
                    buffer[idx] = digit + 'a' - 10;
                    idx++;
                } else {
                    buffer[idx] = digit + 'A' - 10;
                    idx++;
                } 
            }
            n /= system;
        }
    }
    if (sign) {
        buffer[idx] = '-';
        idx++;
    }
    buffer[idx] = '\0';
    int new_idx = 0;
    for (int i = idx - 1; i >= 0; i--) {
        str[new_idx] = buffer[i];
        new_idx++;
    }
    str[new_idx] = '\0';
    return NO_ERRORS;
}

errorCode memoryDump(char *buf, void *num, size_t size) {
    if (buf == NULL || num == NULL) {
        return INPUT_ERROR;
    }
    uint8_t *bytes = (uint8_t*)num;
    for (size_t i = 0; i < size; i++) {
        for (int b = 7; b >= 0; b--) {
            if (((bytes[i] >> b) & 1) == 1) {
                *buf++ = '1';
            } else {
                *buf++ = '0';
            }
        }
        if (i < size - 1) {
            *buf++ = ' ';
        }
    }
    *buf = '\0';
    return NO_ERRORS;
}

errorCode zeckendorfRepresentation(char *buf, unsigned int num) {
    if (buf == NULL) return INPUT_ERROR;
    if (num == 0) {
        strcpy(buf, "01");
        return NO_ERRORS;
    }
    
    unsigned int fibonacci[BUFSIZ];
    fibonacci[0] = 1;
    fibonacci[1] = 2;
    int count = 2;
    while (count < BUFSIZ - 1 && fibonacci[count - 1] <= num) {
        fibonacci[count] = fibonacci[count - 1] + fibonacci[count - 2];
        count++;
    }
    unsigned int new_num = num;
    char temp_buf[BUFSIZ];
    char *temp_ptr = temp_buf;
    int last_used = -2;
    for (int i = count - 2; i >= 0; i--) {
        if (new_num >= fibonacci[i] && (last_used == -2 || i <= last_used - 2)) {
            *temp_ptr++ = '1';
            new_num -= fibonacci[i];
            last_used = i;
        } else {
            *temp_ptr++ = '0';
        }
    }
    *temp_ptr = '\0';
    char *ptr = buf;
    int len = temp_ptr - temp_buf;
    for (int i = len - 1; i >= 0; i--) {
        *ptr++ = temp_buf[i];
    }
    *ptr++ = '1';
    *ptr = '\0';
    
    return NO_ERRORS;
}

int specifierParse(char *str, FILE *file, const char *format, va_list args) {
    char buf[BUFSIZ];
    char *buf_ptr = buf;
    const char *format_ptr = format;
    va_list args_copy;
    va_copy(args_copy, args);

    while (*format_ptr) {
        if (*format_ptr != '%') {
            if (file) {
                fputc(*format_ptr, file);
            } else {
                *buf_ptr++ = *format_ptr;
            }
            format_ptr++;
            continue;
        }
        format_ptr++;

        if (*format_ptr == 'R' && *(format_ptr + 1) == 'o') {
            int num = va_arg(args_copy, int);
            char *roman = toRoman(num);
            if (file) {
                fputs(roman, file);
            } else {
                strcpy(buf_ptr, roman);
                buf_ptr += strlen(roman);
            }
            format_ptr += 2;
        }
        else if (*format_ptr == 'Z' && *(format_ptr + 1) == 'r') {
            unsigned int num = va_arg(args_copy, unsigned int);
            char zek_buf[BUFSIZ];
            zeckendorfRepresentation(zek_buf, num);
            if (file) {
                fputs(zek_buf, file);
            } else {
                strcpy(buf_ptr, zek_buf);
                buf_ptr += strlen(zek_buf);
            }
            format_ptr += 2;
        }
        else if (*format_ptr == 'C' && *(format_ptr + 1) == 'v') {
            int num = va_arg(args_copy, int);
            int system = va_arg(args_copy, int);
            if (system < 2 || system > 36) {
                system = 10;
            }
            char conv_buf[BUFSIZ];
            convertToSystem(num, system, conv_buf, 0);
            if (file) {
                fputs(conv_buf, file);
            } else {
                strcpy(buf_ptr, conv_buf);
                buf_ptr += strlen(conv_buf);
            }
            format_ptr += 2;
        }
        else if (*format_ptr == 'C' && *(format_ptr + 1) == 'V') {
            int num = va_arg(args_copy, int);
            int system = va_arg(args_copy, int);
            if (system < 2 || system > 36) {
                system = 10;
            }
            char conv_buf[BUFSIZ];
            convertToSystem(num, system, conv_buf, 1);
            if (file) {
                fputs(conv_buf, file);
            } else {
                strcpy(buf_ptr, conv_buf);
                buf_ptr += strlen(conv_buf);
            }
            format_ptr += 2;
        }
        else if (*format_ptr == 't' && *(format_ptr + 1) == 'o') {
            char *num_str = va_arg(args_copy, char*);
            int system = va_arg(args_copy, int);
            if (system < 2 || system > 36) {
                system = 10;
            }
            int result;
            errorCode condition = convertFromSystem(num_str, system, 0, &result);
            if (file) {
                if (condition == NO_ERRORS) {
                    fprintf(file, "%d", result);
                } else {
                    fputs("error", file);
                }
            } else {
                if (condition == NO_ERRORS) {
                    char num_buf[BUFSIZ];
                    sprintf(num_buf, "%d", result);
                    strcpy(buf_ptr, num_buf);
                    buf_ptr += strlen(num_buf);
                } else {
                    strcpy(buf_ptr, "error");
                    buf_ptr += 5;
                }
            }
            format_ptr += 2;
        }
        else if (*format_ptr == 'T' && *(format_ptr + 1) == 'O') {
            char *num_str = va_arg(args_copy, char*);
            int system = va_arg(args_copy, int);
            if (system < 2 || system > 36) {
                system = 10;
            }
            int result;
            errorCode condition = convertFromSystem(num_str, system, 1, &result);
            if (file) {
                if (condition == NO_ERRORS) {
                    fprintf(file, "%d", result);
                } else {
                    fputs("error", file);
                }
            } else {
                if (condition == NO_ERRORS) {
                    char num_buf[BUFSIZ];
                    sprintf(num_buf, "%d", result);
                    strcpy(buf_ptr, num_buf);
                    buf_ptr += strlen(num_buf);
                } else {
                    strcpy(buf_ptr, "error");
                    buf_ptr += 5;
                }
            }
            format_ptr += 2;
        }
        else if (*format_ptr == 'm') {
            format_ptr++;
            char mem_buf[BUFSIZ];
            switch(*format_ptr) {
                case 'i': {
                    int num = va_arg(args_copy, int);
                    memoryDump(mem_buf, &num, sizeof(num));
                    break;
                }
                case 'u': {
                    unsigned int num = va_arg(args_copy, unsigned int);
                    memoryDump(mem_buf, &num, sizeof(num));
                    break;
                }
                case 'f': {
                    float num = (float)va_arg(args_copy, double);
                    memoryDump(mem_buf, &num, sizeof(num));
                    break;
                }
                case 'd': {
                    double num = va_arg(args_copy, double);
                    memoryDump(mem_buf, &num, sizeof(num));
                    break;
                }
                default:
                    sprintf(mem_buf, "%%m%c", *format_ptr);
                    break;
            }
            if (file) {
                fputs(mem_buf, file);
            } else {
                strcpy(buf_ptr, mem_buf);
                buf_ptr += strlen(mem_buf);
            }
            format_ptr++;
        }
        else if (*format_ptr == '%') {
            if (file) {
                fputc('%', file);
            } else {
                *buf_ptr++ = '%';
            }
            format_ptr++;
        }
        else {
            char specifier[3] = {'%', *format_ptr, '\0'};
            if (file) {
                switch(*format_ptr) {
                    case 'd': {
                        fprintf(file, specifier, va_arg(args, int));
                        break;
                    }
                    case 'u': {
                        fprintf(file, specifier, va_arg(args, unsigned int)); 
                        break;
                    }
                    case 'x': case 'X': case 'o': {
                        fprintf(file, specifier, va_arg(args, unsigned int)); 
                        break;
                    }
                    case 'c': {
                        fprintf(file, specifier, va_arg(args, int)); 
                        break;
                    }
                    case 's': {
                        fprintf(file, specifier, va_arg(args, char*)); 
                        break;
                    }
                    case 'f': case 'F': case 'e': case 'E': case 'g': case 'G': {
                        fprintf(file, specifier, va_arg(args, double)); 
                        break;
                    }
                    case 'p': {
                        fprintf(file, specifier, va_arg(args, void*)); 
                        break;
                    }
                    default:
                        fprintf(file, "%%%c", *format_ptr); 
                        break;
                }
            } else {
                char buf2[BUFSIZ];
                switch(*format_ptr) {
                    case 'd': {
                        sprintf(buf2, specifier, va_arg(args, int)); 
                        break;
                    }
                    case 'u': {
                        sprintf(buf2, specifier, va_arg(args, unsigned int)); 
                        break;
                    }
                    case 'x': case 'X': case 'o': {
                        sprintf(buf2, specifier, va_arg(args, unsigned int)); 
                        break;
                    }
                    case 'c': {
                        sprintf(buf2, specifier, va_arg(args, int)); 
                        break;
                    }
                    case 's': {
                        sprintf(buf2, specifier, va_arg(args, char*)); 
                        break;
                    }
                    case 'f': case 'F': case 'e': case 'E': case 'g': case 'G': {
                        sprintf(buf2, specifier, va_arg(args, double)); 
                        break;
                    }
                    case 'p': {
                        sprintf(buf2, specifier, va_arg(args, void*)); 
                        break;
                    }
                    default: 
                        sprintf(buf2, "%%%c", *format_ptr); 
                        break;
                }
                strcpy(buf_ptr, buf2);
                buf_ptr += strlen(buf2);
            }
            format_ptr++;
        }
    }

    if (str != NULL && file == NULL) {
        *buf_ptr = '\0';
        strcpy(str, buf);
        return buf_ptr - buf;
    }

    va_end(args_copy);
    return 0;
}

int oversprintf(char *str, const char *format, ...) {
    if (str == NULL || format == NULL) {
        return -1;
    }
    
    va_list args;
    va_start(args, format);
    int result = specifierParse(str, NULL, format, args);
    va_end(args);
    
    return result;
}

int overfprintf(FILE *file, const char *format, ...) {
    if (file == NULL || format == NULL) {
        return -1;
    }
    
    va_list args;
    va_start(args, format);
    int result = specifierParse(NULL, file, format, args);
    va_end(args);
    
    return result;
}