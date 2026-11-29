#ifndef HASH_MAP_UTILS_H
#define HASH_MAP_UTILS_H

#include <stdbool.h>

typedef struct HashNode {
    int key;
    void* value;
    struct HashNode* next;
} HashNode;

typedef struct HashMap {
    int length;
    const int hashBucketsCount;
    const int dataTypeSize;
    HashNode** buckets;
} HashMap;

typedef struct HashMapNameSpace {
    HashMap* (*create)(int hashBucketsCount, int dataTypeSize);
    void (*destroy)(HashMap** map);
    void* (*get)(HashMap* map, int key);
    bool (*put)(HashMap* map, int key, void* value);
    bool (*remove)(HashMap* map, int key);
} HashMapNameSpace;

extern const HashMapNameSpace HashMapAPI;

#endif