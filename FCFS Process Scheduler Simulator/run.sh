#!/bin/bash

gcc -Wall -Wextra \
    -Iinclude \
    main.c \
    lib/scheduler.c \
    lib/hashMap.c \
    lib/queue.c \
    lib/inputStream.c \
    -o processScheduler && ./processScheduler "$@"

rm -f ./processScheduler