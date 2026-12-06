#!/bin/bash

gcc -Wall -Wextra \
    -Iinclude \
    main.c \
    lib/analyzer.c \
    lib/commands.c \
    lib/common.c \
    lib/heap.c \
    lib/sortedList.c \
    -o iccAnalyzer && ./iccAnalyzer "$@"

rm -f ./iccAnalyzer
