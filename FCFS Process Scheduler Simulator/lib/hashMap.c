#include <stdlib.h>
#include <string.h>

#include "hashMap.h"


static int hashFunction(int key, int bucketsCount) {
    if(key < 0) return -1;
    return key % bucketsCount;
}


static void* getFromHashMap(HashMap* map, const int key) {
    if(map == NULL) return NULL;

    int index = hashFunction(key, map->bucketsCounts);
    if(index < 0) return NULL;

    HashMapNode* current = map->buckets[index];

    while(current != NULL) {
        if(current->key == key) {
            return current->data;
        }

        current = current->next;
    }

    return NULL;
}


static bool hasKeyInHashMap(HashMap* map, int key) {
    if(map == NULL) return false;

    int index = hashFunction(key, map->bucketsCounts);
    if(index < 0) return false;

    HashMapNode* current = map->buckets[index];

    while(current != NULL) {
        if(current->key == key) {
            return true;
        }

        current = current->next;
    }

    return false;
}


static bool putInHashMap(HashMap* map, int key, void* value) {
    if(map == NULL || value == NULL) return false;

    int index = hashFunction(key, map->bucketsCounts);
    if(index < 0) return false;

    HashMapNode* current = map->buckets[index];

    while(current != NULL) {
        if(current->key == key) {
            memcpy(current->data, value, map->dataTypeSize);
            return true;
        }

        current = current->next;
    }

    HashMapNode* node = malloc(sizeof(HashMapNode));
    if(node == NULL) return false;

    memcpy(node, &(HashMapNode){
        .key = key,
        .data = malloc(map->dataTypeSize),
        .next = NULL
    }, sizeof(HashMapNode));

   
    if(node->data == NULL) {
        free(node);
        return false;
    }

    memcpy(node->data, value, map->dataTypeSize);
    node->next = map->buckets[index];
    map->buckets[index] = node;
    map->length += 1;

    return true;
}


static bool removeFromHashMap(HashMap* map, int key) {
    if(map == NULL) return false;

    int index = hashFunction(key, map->bucketsCounts);
    if(index < 0) return false;

    HashMapNode* current = map->buckets[index];
    HashMapNode* prev = NULL;

    while(current != NULL) {
        if(current->key == key) {
            if(prev == NULL) {
                map->buckets[index] = current->next;
            } else {
                prev->next = current->next;
            }

            free(current->data);
            free(current);

            map->length -= 1;
            return true;
        }

        prev = current;
        current = current->next;
    }

    return false;
}


static HashMap* createHashMap(int bucketsCount, int dataTypeSize) {
    HashMap* map = malloc(sizeof(HashMap));
    if(map == NULL) return NULL;

    memcpy(map, &(HashMap){
        .length = 0,
        .bucketsCounts = bucketsCount,
        .dataTypeSize = dataTypeSize,
        .buckets = calloc(bucketsCount, sizeof(HashMapNode*))
    }, sizeof(HashMap));
    
    if(map->buckets == NULL) {
        free(map);
        return NULL;
    }

    return map;
}


static void destroyHashMap(HashMap** map) {
    if(map == NULL || *map == NULL) return;

    for(int i = 0; i < (*map)->bucketsCounts; i++) {
        HashMapNode* current = (*map)->buckets[i];
        HashMapNode* next;
        while(current != NULL) {
            next = current->next;
            free(current->data);
            free(current);
            current = next;
        }
    }

    free((*map)->buckets);
    free(*map);
    *map = NULL;
}


const HashMapNamespace HashMapApi = {
    .create = createHashMap,
    .destroy = destroyHashMap,
    .get = getFromHashMap,
    .put = putInHashMap,
    .remove = removeFromHashMap,
    .has = hasKeyInHashMap
};