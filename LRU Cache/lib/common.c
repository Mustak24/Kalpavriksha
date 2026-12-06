#include <ctype.h>
#include <errno.h>
#include <limits.h>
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
                if(resultLineLength != NULL) {
                    *resultLineLength = lineLength;
                }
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
            if(inputBufferLength > 0 && inputBuffer[inputBufferLength - 1] == '\r') {
                inputBuffer[inputBufferLength - 1] = '\0';
                inputBufferLength--;
            }
        }

        char* temp = (char*)realloc(line, (lineLength + inputBufferLength + 1) * sizeof(char));
        if(temp == NULL) {
            free(line);
            return NULL;
        }

        line = temp;
        memcpy(line + lineLength, inputBuffer, inputBufferLength + 1);
        lineLength += inputBufferLength;
    }

    if(resultLineLength != NULL) {
        *resultLineLength = lineLength;
    }
    return line;
}


bool parseInteger(const char* str, int* result) {
    if(str == NULL || result == NULL || str[0] == '\0') return false;

    if(str[0] != '-' && str[0] != '+' && !isdigit((unsigned char)str[0])) {
        return false;
    }

    if((str[0] == '-' || str[0] == '+') && str[1] == '\0') {
        return false;
    }

    errno = 0;
    char* endPtr = NULL;
    long parsed = strtol(str, &endPtr, 10);

    if(errno == ERANGE || *endPtr != '\0' || parsed < INT_MIN || parsed > INT_MAX) {
        return false;
    }

    *result = (int)parsed;
    return true;
}