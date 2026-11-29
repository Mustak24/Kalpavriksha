#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"


void clearInputBuffer(void) {
    int inputChar;
    while((inputChar = getchar()) != '\n' && inputChar != EOF);
}

int normalizeIndex(int index, int length) {
    if(length <= 0) return -1;

    if(index < 0) {
        index = length + index;
    }

    if(index < 0 || index >= length) {
        return -1;
    }

    return index;
}


char* readLine(size_t* resultLineLength) {
    size_t lineLength = 0;
    char* line = (char*)malloc(sizeof(char));
    if(line == NULL) return NULL;
    
    line[0] = '\0';
    bool isInputComplete = false;

    while(!isInputComplete) {
        char inputBuffer[INPUT_BUFFER_SIZE];
        if(fgets(inputBuffer, INPUT_BUFFER_SIZE, stdin) == NULL) {
            if(lineLength > 0) {
                return line;
            }
            free(line);
            return NULL;
        }

        size_t inputBufferLength = strlen(inputBuffer);

        isInputComplete = (
            (inputBufferLength + 1) < INPUT_BUFFER_SIZE ||
            (inputBufferLength > 0 && inputBuffer[inputBufferLength - 1] == '\n')
        );
        
        if(inputBufferLength > 0 && inputBuffer[inputBufferLength - 1] == '\n') {
            inputBuffer[inputBufferLength - 1] = '\0';
            inputBufferLength--;
        }
       
        lineLength += inputBufferLength;

        char* temp = malloc((lineLength + 1) * sizeof(char));
        if(temp == NULL) {
            free(line);
            return NULL;
        }

        snprintf(temp, (lineLength + 1), "%s%s", line, inputBuffer);
        free(line);

        line = temp;
    }

    *resultLineLength = lineLength;
    return line;
}


bool parseInteger(const char* str, int* result) {
    if(str == NULL || result == NULL) return false;

    *result = 0;
    while(*str != '\0') {
        if(*str < '0' || *str > '9') {
            return false;
        }

        *result = (*result * 10) + (*str - '0');
        str++;
    }

    return true;
}