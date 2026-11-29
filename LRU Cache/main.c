#include <stdio.h>
#include <stdbool.h>

#include "commands.h"
#include "lruCache.h"

int main() {
    LRUCache* cache = NULL;
    bool shouldExit = false;

    while(!shouldExit) {
        printf(">>> ");
        handleTerminalInput(&cache, &shouldExit);
    }

    printf("Exiting program!\n");
    return 0;
}