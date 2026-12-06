#ifndef HASH_MAP_H
#define HASH_MAP_H

#include <stdbool.h>

#define HASHMAP_DEFAULT_BUCKETS_COUNT 1024

typedef struct HashMapNode {
    const int key;
    void* data;
    struct HashMapNode* next;
} HashMapNode;

typedef struct HashMap {
    int length;
    HashMapNode** buckets;
    const int dataTypeSize;
    const int bucketsCounts;
} HashMap;

typedef struct HashMapNamespace {
    HashMap* (*create)(int bucketsCounts, int dataTypeSize);
    void (*destroy)(HashMap** map);

    void* (*get)(HashMap* map, const int key);
    bool (*put)(HashMap* map, int key, void* value);
    bool (*remove)(HashMap* map, int key);
    bool (*has)(HashMap* map, int key);
} HashMapNamespace;

extern const HashMapNamespace HashMapApi;

#endif