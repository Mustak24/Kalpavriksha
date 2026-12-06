#ifndef LRU_CACHE_H
#define LRU_CACHE_H

#include <stdbool.h>

#include "doublyLinkedList.h"
#include "hashMap.h"

#define LRU_CACHE_MIN_CAPACITY 1
#define LRU_CACHE_MAX_CAPACITY 1000


typedef struct {
    int key;
    char* value;
} LRUCacheNodeMetadata;

typedef struct {
    int capacity;

    DoublyLinkedList* queue;
    HashMap* map;
} LRUCache;


typedef struct {
    LRUCache* (*create)(int capacity);
    void (*destroy)(LRUCache** cache);

    bool (*put)(LRUCache* cache, int key, char* value);
    char* (*get)(LRUCache* cache, int key);
} LRUCacheNameSpace;

extern const LRUCacheNameSpace LRUCacheAPI;

#endif