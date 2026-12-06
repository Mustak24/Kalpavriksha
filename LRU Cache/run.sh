#!/bin/bash

gcc -Wall -Wextra \
    -Iinclude \
    main.c \
    lib/commands.c \
    lib/lruCache.c \
    lib/common.c \
    lib/doublyLinkedList.c \
    lib/hashMap.c \
    -o lruCache && ./lruCache
    
rm -f ./lruCache