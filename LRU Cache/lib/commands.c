#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "commands.h"
#include "lruCache.h"
#include "common.h"


static void handleCreateCache(LRUCache** cache, int capacity) {
    if(cache == NULL || *cache != NULL) {
        printf("Cache already exists or invalid cache pointer\n");
        return;
    }

    if(
        capacity < LRU_CACHE_MIN_CAPACITY || 
        capacity > LRU_CACHE_MAX_CAPACITY
    ) {
        printf(
            "Invalid capacity provided: %d. Must be between %d and %d\n", 
            capacity, 
            LRU_CACHE_MIN_CAPACITY, 
            LRU_CACHE_MAX_CAPACITY
        );

        return;
    }

    *cache = LRUCacheAPI.create(capacity);
    if(*cache == NULL) {
        printf("Failed to create cache with capacity %d\n", capacity);
        return;
    }

    printf("Created cache with capacity %d\n", capacity);
}

static void handleGet(LRUCache* cache, int key) {
    if(cache == NULL) {
        printf("Cache is not initialized\n");
        return;
    }

    if(key < 0) {
        printf("Invalid key provided: %d\n", key);
        return;
    }

    char* value = LRUCacheAPI.get(cache, key);
    if(value == NULL) {
        printf("Key %d not found in cache\n", key);
        return;
    }
        
    printf("Value for key %d: %s\n", key, value);
}

static void handlePut(LRUCache* cache, int key, char* value) { 
    if(cache == NULL) {
        printf("Cache is not initialized\n");
        return;
    }

    if(key < 0) {
        printf("Invalid key provided: %d\n", key);
        return;
    }

    if(value == NULL) {
        printf("Invalid value provided for key %d\n", key);
        return;
    }

    if(!LRUCacheAPI.put(cache, key, value)) {
        printf("Failed to insert key-value pair (%d, %s) into cache\n", key, value);
        return;
    }
    
    printf("Inserted key-value pair (%d, %s) into cache\n", key, value);
}



void handleTerminalInput(LRUCache** cache, bool* shouldExit) {
    if(cache == NULL || shouldExit == NULL) return;

    size_t commandLength = 0;
    char* command = readLine(&commandLength);
    if(command == NULL) {
        LRUCacheAPI.destroy(cache);
        *shouldExit = true;
        return;
    }
    
    char arg1[COMMAND_ARG_LEN + 1] = {0};
    char arg2[COMMAND_ARG_LEN + 1] = {0};
    char arg3[COMMAND_ARG_LEN + 1] = {0};

    int argCount = sscanf(command, 
        "%" STRINGIFY(COMMAND_ARG_LEN) 
        "s %" STRINGIFY(COMMAND_ARG_LEN) 
        "s %" STRINGIFY(COMMAND_ARG_LEN) "s", 
        arg1, arg2, arg3
    );

    if(argCount <= 0) {
        free(command);
        return;
    }
    
    if(strcmp(arg1, "create") == 0) {
        int capacity;
        if(argCount != 2 || !parseInteger(arg2, &capacity)) {
            printf("Invalid capacity provided\n");
            free(command);
            return;
        }

        handleCreateCache(cache, capacity);
        free(command);
        return;
    } 
    
    if(strcmp(arg1, "get") == 0) {
        int key;
        if(argCount != 2 || !parseInteger(arg2, &key)) {
            printf("Invalid key provided\n");
            free(command);
            return;
        }

        handleGet(*cache, key);
        free(command);
        return;
    } 
    
    if(strcmp(arg1, "put") == 0) {
        int key;
        if(argCount < 2 || !parseInteger(arg2, &key)) {
            printf("Invalid key provided\n");
            free(command);
            return;
        }

        if(argCount != 3 || arg3[0] == '\0') {
            printf("Invalid value provided for key %d\n", key);
            free(command);
            return;
        }
        
        handlePut(*cache, key, arg3);
        free(command);
        return;
    }

    if(strcmp(arg1, "exit") == 0 && argCount == 1) {
        LRUCacheAPI.destroy(cache);
        free(command);
        *shouldExit = true;
        return;
    }
    
    printf("Unknown command: %s\n", arg1);
    if(*cache == NULL) { 
        printf("Available commands:\n");
        printf("create <capacity>\n");
        printf("exit\n");
    } else {
        printf("Available commands:\n");
        printf("get <key>\n");
        printf("put <key> <value>\n");
        printf("exit\n");
    }

    free(command);
}