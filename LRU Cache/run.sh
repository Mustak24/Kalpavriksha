#!/bin/bash

gcc -Wall -Wextra \
    -Ilib \
    -Ilib/commands \
    -Ilib/lruCache \
    -Ilib/utils \
    -Ilib/utils/common \
    -Ilib/utils/doublyLinkedList \
    -Ilib/utils/hashMap \
    main.c \
    lib/commands/commands.c \
    lib/lruCache/lruCache.c \
    lib/utils/common/common.c \
    lib/utils/doublyLinkedList/doublyLinkedList.c \
    lib/utils/hashMap/hashMap.c \
    -o lruCache && ./lruCache
    
rm -f ./lruCache