#include <stdio.h>
#include <limits.h>
#include <stdint.h>
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>
#include <ctype.h>
#include "lab4.h"

int isRoman(char c) {
    if (c == 'X' || c == 'I' || c == 'L' || c == 'V' || c == 'C' || c == 'M' || c == 'D') {
        return 1;
    }
    return 0;
}

errorCode parseRoman(const char *str, int *result) {
    if (str == NULL || result == NULL) {
        return INPUT_ERROR;
    }
    int num = 0;
    int i = 0;
    int len = strlen(str);
    while (i < len) {
        if (i + 1 < len) {
            if (str[i] == 'C' && str[i + 1] == 'M') {
                num += 900;
                i += 2;
                continue;
            }
            if (str[i] == 'C' && str[i + 1] == 'D') {
                num += 400;
                i += 2;
                continue;
            }
            if (str[i] == 'X' && str[i + 1] == 'C') {
                num += 90;
                i += 2;
                continue;
            }
            if (str[i] == 'X' && str[i + 1] == 'L') {
                num += 40;
                i += 2;
                continue;
            }
            if (str[i] == 'I' && str[i+1] == 'X') {
                num += 9;
                i += 2;
                continue;
            }
            if (str[i] == 'I' && str[i + 1] == 'V') {
                num += 4;
                i += 2;
                continue;
            }
        }
        switch (str[i]) {
            case 'M': {
                num += 1000; 
                break;
            }
            case 'D': {
                num += 500; 
                break;
            }
            case 'C': {
                num += 100; 
                break;
            }
            case 'L': {
                num += 50; 
                break;
            }
            case 'X': {
                num += 10; 
                break;
            }
            case 'V': {
                num += 5; 
                break;
            }
            case 'I': {
                num += 1; 
                break;
            }
            default:
                return INPUT_ERROR;
        }
        i++;
    }
    if (num < 1 || num > 3999) {
        return INPUT_ERROR;
    }
    *result = num;
    return NO_ERRORS;
}

errorCode parseZeckendorf(const char *str, unsigned int *result) {
    if (!str || !result) {
        return INPUT_ERROR;
    }
    int len = strlen(str);
    if (len == 0 || str[len-1] != '1') {
        return INPUT_ERROR;
    }
    if (len == 1) {
        *result = 0;
        return NO_ERRORS;
    }
    unsigned int fibonacci[BUFSIZ];
    fibonacci[0] = 1;
    fibonacci[1] = 2;
    int count = 2;
    
    while (count < len) {
        fibonacci[count] = fibonacci[count - 1] + fibonacci[count - 2];
        count++;
    }
    unsigned int num = 0;
    for (int i = 0; i < len - 1; i++) {
        if (str[i] == '1') {
            if (i > 0 && str[i - 1] == '1') {
                return INPUT_ERROR;
            }
            num += fibonacci[i];
        } else if (str[i] != '0') {
            return INPUT_ERROR;
        }
    }
    
    *result = num;
    return NO_ERRORS;
}

errorCode parseBaseNumber(const char *str, int *result, int system, int upper) {
    if (str == NULL || result == NULL) {
        return INPUT_ERROR;
    }
    if (system < 2 || system > 36) {
        system = 10;
    }
    while (*str == ' ' || *str == '\t') {
        str++;
    }
    
    if (*str == '\0') {
        return INPUT_ERROR;
    }

    int sign = 0;
    long long num = 0;

    if (*str == '-') {
        sign = 1;
        str++;
    }
    if (*str == '\0') {
        return INPUT_ERROR;
    }
    while (*str != '\0') {
        int digit;
        
        if (*str >= '0' && *str <= '9') {
            digit = *str - '0';
        } else if (!upper && *str >= 'a' && *str <= 'z') {
            digit = *str - 'a' + 10;
        } else if (upper && *str >= 'A' && *str <= 'Z') {
            digit = *str - 'A' + 10;
        } else {
            break;
        }
        if (digit >= system) {
            return INPUT_ERROR;
        }
        if (num > (LLONG_MAX - digit) / system) {
            return INPUT_ERROR;
        }
        
        num = num * system + digit;
        str++;
    }
    if (sign) {
        num *= -1;
    }
    if (num > INT_MAX || num < INT_MIN) {
        return INPUT_ERROR;
    }
    
    *result = (int)num;
    return NO_ERRORS;
}

int parseSpecifiers(const char *str, FILE *file, const char *format, va_list args) {
    const char *format_ptr = format;
    const char *str_ptr = str;
    int count = 0;
    va_list args_copy;
    va_copy(args_copy, args);

    while (*format_ptr) {
        while (isspace(*format_ptr)) {
            format_ptr++;
        }
        if (*format_ptr == '\0') {
            break;
        }

        if (*format_ptr != '%') {
            if (file) {
                int c;
                while ((c = fgetc(file)) != EOF && isspace(c)) {}
                if (c == EOF || c != *format_ptr) {
                    if (c != EOF) {
                        ungetc(c, file);
                    }
                    break;
                }
            } else {
                while (isspace(*str_ptr)) {
                    str_ptr++;
                }
                if (*str_ptr != *format_ptr) {
                    break;
                }
                str_ptr++;
            }
            format_ptr++;
            continue;
        }

        format_ptr++;

        if (strncmp(format_ptr, "Ro", 2) == 0) {
            int *num_ptr = va_arg(args_copy, int*);
            char roman_buf[BUFSIZ] = {0};
            int i = 0;

            if (file) {
                int c;
                while ((c = fgetc(file)) != EOF && isspace(c)) {}
                if (c != EOF && isRoman(c)) {
                    roman_buf[i] = (char)c;
                    i++;
                    while ((c = fgetc(file)) != EOF && isRoman(c) && i < BUFSIZ - 1) {
                        roman_buf[i] = (char)c;
                        i++;
                    }
                    if (c != EOF && !isRoman(c)) {
                        ungetc(c, file);
                    }
                }
            } else {
                while (isspace(*str_ptr)) {
                    str_ptr++;
                }
                while (isRoman(*str_ptr) && i < BUFSIZ - 1) {
                    roman_buf[i++] = *str_ptr++;
                }
            }
            roman_buf[i] = '\0';
            
            if (i > 0 && parseRoman(roman_buf, num_ptr) == NO_ERRORS) {
                count++;
            }
            format_ptr += 2;
        }
        else if (strncmp(format_ptr, "Zr", 2) == 0) {
            unsigned int *num_ptr = va_arg(args_copy, unsigned int*);
            char z_buf[BUFSIZ] = {0};
            int i = 0;

            if (file) {
                int c;
                while ((c = fgetc(file)) != EOF && isspace(c)) {}
                if (c != EOF && (c == '0' || c == '1')) {
                    z_buf[i] = (char)c;
                    i++;
                    while ((c = fgetc(file)) != EOF && (c == '0' || c == '1') && i < BUFSIZ - 1) {
                        z_buf[i] = (char)c;
                        i++;
                    }
                    if (c != EOF && c != '0' && c != '1') {
                        ungetc(c, file);
                    }
                }
            } else {
                while (isspace(*str_ptr)) {
                    str_ptr++;
                }
                while ((*str_ptr == '0' || *str_ptr == '1') && i < BUFSIZ - 1) {
                    z_buf[i] = *str_ptr++;
                    i++;
                }
            }
            z_buf[i] = '\0';
            
            if (i > 0 && parseZeckendorf(z_buf, num_ptr) == NO_ERRORS) {
                count++;
            }
            format_ptr += 2;
        }
        else if (strncmp(format_ptr, "Cv", 2) == 0) {
            int *num_ptr = va_arg(args_copy, int*);
            int system = va_arg(args_copy, int);
            char num_buf[BUFSIZ] = {0};
            int i = 0;

            if (file) {
                int c;
                while ((c = fgetc(file)) != EOF && isspace(c)) {}
                if (c != EOF && (isdigit(c) || (c >= 'a' && c <= 'z'))) {
                    num_buf[i] = (char)c;
                    i++;
                    while ((c = fgetc(file)) != EOF && (isdigit(c) || (c >= 'a' && c <= 'z')) && i < BUFSIZ - 1) {
                        num_buf[i] = (char)c;
                        i++;
                    }
                    if (c != EOF && !isdigit(c) && !(c >= 'a' && c <= 'z')) {
                        ungetc(c, file);
                    }
                }
            } else {
                while (isspace(*str_ptr)) {
                    str_ptr++;
                }
                while ((isdigit(*str_ptr) || (*str_ptr >= 'a' && *str_ptr <= 'z')) && i < BUFSIZ - 1) {
                    num_buf[i] = *str_ptr++;
                    i++;
                }
            }
            num_buf[i] = '\0';
            
            if (i > 0 && parseBaseNumber(num_buf, num_ptr, system, 0) == NO_ERRORS) {
                count++;
            }
            format_ptr += 2;
        }
        else if (strncmp(format_ptr, "CV", 2) == 0) {
            int *num_ptr = va_arg(args_copy, int*);
            int system = va_arg(args_copy, int);
            char num_buf[BUFSIZ] = {0};
            int i = 0;

            if (file) {
                int c;
                while ((c = fgetc(file)) != EOF && isspace(c)) {}
                if (c != EOF && (isdigit(c) || (c >= 'A' && c <= 'Z'))) {
                    num_buf[i] = (char)c;
                    i++;
                    while ((c = fgetc(file)) != EOF && (isdigit(c) || (c >= 'A' && c <= 'Z')) && i < BUFSIZ - 1) {
                        num_buf[i] = (char)c;
                        i++;
                    }
                    if (c != EOF && !isdigit(c) && !(c >= 'A' && c <= 'Z')) {
                        ungetc(c, file);
                    }
                }
            } else {
                while (isspace(*str_ptr)) {
                    str_ptr++;
                }
                while ((isdigit(*str_ptr) || (*str_ptr >= 'A' && *str_ptr <= 'Z')) && i < BUFSIZ - 1) {
                    num_buf[i] = *str_ptr++;
                    i++;
                }
            }
            num_buf[i] = '\0';
            
            if (i > 0 && parseBaseNumber(num_buf, num_ptr, system, 1) == NO_ERRORS) {
                count++;
            }
            format_ptr += 2;
        }
        else if (*format_ptr == '%') {
            if (file) {
                int c;
                while ((c = fgetc(file)) != EOF && isspace(c)) {}
                if (c == EOF || c != '%') {
                    if (c != EOF) {
                        ungetc(c, file);
                    }
                    break;
                }
            } else {
                while (isspace(*str_ptr)) {
                    str_ptr++;
                }
                if (*str_ptr != '%') {
                    break;
                }
                str_ptr++;
            }
            format_ptr++;
        }
        else {
            char specifier[3] = {'%', *format_ptr, '\0'};
            void *arg = va_arg(args_copy, void*);
            
            if (file) {
                int c;
                while ((c = fgetc(file)) != EOF && isspace(c)) {}
                if (c != EOF) {
                    ungetc(c, file);
                }
                
                if (fscanf(file, specifier, arg) == 1) {
                    count++;
                } else {
                    break;
                }
            } else {
                while (isspace(*str_ptr)) {
                    str_ptr++;
                }
                
                int scanned = sscanf(str_ptr, specifier, arg);
                if (scanned == 1) {
                    count++;
                    while (*str_ptr && !isspace(*str_ptr)) {
                        str_ptr++;
                    }
                } else {
                    break;
                }
            }
            format_ptr++;
        }
    }

    va_end(args_copy);
    return count;
}

int overfscanf(FILE *file, const char *format, ...) {
    if (file == NULL || format == NULL) {
        return -1;
    }
    
    va_list args;
    va_start(args, format);
    int result = parseSpecifiers(NULL, file, format, args);
    va_end(args);
    return result;
}

int oversscanf(const char *str, const char *format, ...) {
    if (str == NULL || format == NULL) {
        return -1;
    }
    
    va_list args;
    va_start(args, format);
    int result = parseSpecifiers(str, NULL, format, args);
    va_end(args);
    return result;
}