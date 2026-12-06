#ifndef COMMANDS_H
#define COMMANDS_H

#include "lruCache.h"

#define COMMAND_ARG_LEN 1024

void handleTerminalInput(LRUCache** cache, bool* shouldExit);

#endif