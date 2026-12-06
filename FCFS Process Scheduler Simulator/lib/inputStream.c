#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "inputStream.h"


static void clearInputBuffer(void) {
    int bufferChar;
    while((bufferChar = getchar()) != '\n' && bufferChar != EOF);
}


static char* readLine(int maxLength) {
    char* line = (char*)malloc((maxLength + 2) * sizeof(char));
    if (line == NULL) return NULL;

    if (fgets(line, maxLength, stdin) == NULL) {
        free(line);
        return NULL;
    }

    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
        line[len - 1] = '\0';
    } else {
        clearInputBuffer();
    }

    return line;
}


static bool readInt(int* value, int min, int max) {
    while(scanf("%d", value) != 1 || *value < min || *value > max) {
        if(feof(stdin)) {
            return false;
        }

        printf("Invalid input. Please enter an integer between %d and %d: ", min, max);
        clearInputBuffer();
    }

    clearInputBuffer();
    return true;
}


static bool parseProcessCreateCommand(
    const char* line,
    char* processName,
    int* processId,
    int* burstTime,
    int* IOStartTime,
    int* IODuration
) {
    char ioStartBuffer[16];
    char ioDurationBuffer[16];

    if(sscanf(
        line,
        "%31s %d %d %15s %15s",
        processName,
        processId,
        burstTime,
        ioStartBuffer,
        ioDurationBuffer
    ) != 5) {
        return false;
    }

    if(strcmp(processName, "kill") == 0 || strcmp(processName, "KILL") == 0) {
        return false;
    }

    if(strcmp(ioStartBuffer, "-") == 0) {
        *IOStartTime = 0;
    } else if(sscanf(ioStartBuffer, "%d", IOStartTime) != 1) {
        return false;
    }

    if(strcmp(ioDurationBuffer, "-") == 0) {
        *IODuration = 0;
    } else if(sscanf(ioDurationBuffer, "%d", IODuration) != 1) {
        return false;
    }

    return true;
}


static bool parseProcessKillCommand(
    const char* line,
    int* processId,
    int* killTime
) {
    if(
        sscanf(line, "kill %d %d", processId, killTime) != 2 &&
        sscanf(line, "KILL %d %d", processId, killTime) != 2
    ) {
        return false;
    }

    return true;
}


const InputStreamNamespace InputStreamApi = {
    .readLine = readLine,
    .readInt = readInt,
    .clearInputBuffer = clearInputBuffer,
    .parseProcessCreateCommand = parseProcessCreateCommand,
    .parseProcessKillCommand = parseProcessKillCommand
};