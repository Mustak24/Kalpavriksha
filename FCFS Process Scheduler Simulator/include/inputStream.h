#ifndef COMMON_H
#define COMMON_H

#include <stdbool.h>

#include "scheduler.h"

#define MAX_INPUT_LENGTH 256


typedef struct InputStreamNamespace {
    void (*clearInputBuffer)(void);
    char* (*readLine)(int maxLength);
    bool (*readInt)(int* value, int min, int max);

    bool (*parseProcessCreateCommand)(
        const char* line,
        char* processName,
        int* processId, 
        int* burstTime, 
        int* IOStartTime, 
        int* IODuration
    );

    bool (*parseProcessKillCommand)(
        const char* line,
        int* processId,
        int* killTime
    );
} InputStreamNamespace;


extern const InputStreamNamespace InputStreamApi;


#endif 