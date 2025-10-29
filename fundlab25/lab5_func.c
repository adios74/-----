#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lab5.h"

errorCode findBreakPoint(char *start, char **point) {
    char *temp = start;
    int char_count = 0;
    char *last_space = NULL;
    
    while (*temp && char_count <= 80) {
        if (*temp == ' ') {
            last_space = temp;
        }
        char_count++;
        temp++;
    }
    if (last_space != NULL && last_space > start) {
        *point = last_space;
        return NO_ERRORS;
    }
    return INPUT_ERROR;
}

errorCode justifyLine(char *line, FILE* file2) {
    int length = strlen(line);
    while (length > 0 && isspace((unsigned char)line[length - 1])) {
        line[length - 1] = '\0';
        length--;
    }
    
    if (length == 0) {
        fprintf(file2, "\n");
        return NO_ERRORS;
    }
    
    if (length == 80) {
        fprintf(file2, "%s\n", line);
        return NO_ERRORS;
    }
    
    int space_slots = 0;
    int in_space = 0;
    for (int i = 0; i < length; i++) {
        if (isspace((unsigned char)line[i]) && !in_space) {
            space_slots++;
            in_space = 1;
        } else if (!isspace((unsigned char)line[i])) {
            in_space = 0;
        }
    }
    
    if (space_slots == 0) {
        fprintf(file2, "%s\n", line);
        return NO_ERRORS;
    }
    
    int spaces_needed = 80 - length;

    char formatted[81] = {0};
    int formatted_index = 0;
    int spaces_processed = 0;
    in_space = 0;

    for (int i = 0; i < length; i++) {
        formatted[formatted_index] = line[i];
        formatted_index++;
        
        if (isspace((unsigned char)line[i]) && !in_space) {
            in_space = 1;
            spaces_processed++;
            int spaces_to_add = spaces_needed / space_slots;
            if (spaces_processed <= spaces_needed % space_slots) {
                spaces_to_add++;
            }
            for (int j = 0; j < spaces_to_add; j++) {
                formatted[formatted_index] = ' ';
                formatted_index++;
            }
        } else if (!isspace((unsigned char)line[i])) {
            in_space = 0;
        }
    }
    
    formatted[formatted_index] = '\0';
    fprintf(file2, "%s\n", formatted);
    return NO_ERRORS;
}

errorCode formatLine(char *line, FILE* file2) {
    while (isspace((unsigned char)*line)) {
        line++;
    }
    
    int length = strlen(line);
    
    if (length <= 80) {
        fprintf(file2, "%s\n", line);
        return NO_ERRORS;
    } else {
        char *start = line;
        while (strlen(start) > 80) {
            char *break_point = NULL;
            if (findBreakPoint(start, &break_point) != NO_ERRORS) {
                return INPUT_ERROR;
            }
            
            int piece_length = break_point - start;
            char piece[81];
            strncpy(piece, start, piece_length);
            piece[piece_length] = '\0';
        
            if (justifyLine(piece, file2) != NO_ERRORS) {
                return FORMATTING_ERROR;
            }

            start = break_point;
            while (*start && isspace((unsigned char)*start)) {
                start++;
            }
        }
        
        if (*start) {
            if (justifyLine(start, file2) != NO_ERRORS) {
                return FORMATTING_ERROR;
            }
        }
    }
    
    return NO_ERRORS;
}