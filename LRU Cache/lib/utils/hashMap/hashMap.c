#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "hashMap.h"


static int getHashOf(int key, int capacity) {
    int hash = key % capacity;
    return hash < 0 ? hash + capacity : hash;
}

static HashNode* createHashNode(int key, void* value, int dataTypeSize) {
    HashNode* newNode = (HashNode*)malloc(sizeof(HashNode));
    if(newNode == NULL) {
        return NULL;
    }

    newNode->value = malloc(dataTypeSize);
    if(newNode->value == NULL) {
        free(newNode);
        return NULL;
    }

    memcpy(newNode->value, value, dataTypeSize);

    newNode->key = key;
    newNode->next = NULL;
    return newNode;
}

static bool putInHashMap(HashMap* map, int key, void* value) {
    if(map == NULL || value == NULL) return false;

    int hash = getHashOf(key, map->hashBucketsCount);
    HashNode* hashNode = map->buckets[hash];

    while(hashNode != NULL) {
        if(hashNode->key == key) {
            memcpy(hashNode->value, value, map->dataTypeSize);
            return true;
        }
        hashNode = hashNode->next;
    }

    HashNode* newNode = createHashNode(key, value, map->dataTypeSize);
    if(newNode == NULL) return false;

    newNode->next = map->buckets[hash];
    map->buckets[hash] = newNode;
    map->length += 1;
    return true;
}

static void* getFromHashMap(HashMap* map, int key) {
    if(map == NULL) return NULL;

    int hash = getHashOf(key, map->hashBucketsCount);

    HashNode* hashNode = map->buckets[hash];
    while(hashNode != NULL) {
        if(hashNode->key == key) {
            return hashNode->value;
        }

        hashNode = hashNode->next;
    }

    return NULL;
}

static bool removeFromHashMap(HashMap* map, int key) {
    if(map == NULL) return false;

    int hash = getHashOf(key, map->hashBucketsCount);

    HashNode* hashNode = map->buckets[hash];
    HashNode* prevNode = NULL;

    while(hashNode != NULL) {
        if(hashNode->key == key) {
            if(prevNode == NULL) {
                map->buckets[hash] = hashNode->next;
            } else {
                prevNode->next = hashNode->next;
            }

            free(hashNode->value);
            free(hashNode);
            map->length -= 1;
            return true;
        }

        prevNode = hashNode;
        hashNode = hashNode->next;
    }

    return false;
}



static HashMap* createHashMap(const int hashBucketsCount, const int dataTypeSize) {
    if(hashBucketsCount <= 0 || dataTypeSize <= 0) return NULL;

    HashMap* hashMap = (HashMap*)malloc(sizeof(HashMap));
    if(hashMap == NULL) return NULL;

    memcpy(
        hashMap, 
        &(HashMap){
            .hashBucketsCount = hashBucketsCount, 
            .length = 0, 
            .dataTypeSize = dataTypeSize, 
            .buckets = NULL
        }, 
        sizeof(HashMap)
    );

    hashMap->buckets = (HashNode**)calloc(hashBucketsCount, sizeof(HashNode*));
    if(hashMap->buckets == NULL) {
        free(hashMap);
        return NULL;
    }

    return hashMap;
}


static void destroyHashMap(HashMap** map) {
    if(map == NULL || *map == NULL) return;

    for(int i = 0; i < (*map)->hashBucketsCount; i++) {
        HashNode* currentNode = (*map)->buckets[i];
        while(currentNode != NULL) {
            HashNode* nextNode = currentNode->next;
            free(currentNode->value);
            free(currentNode);
            currentNode = nextNode;
        }
    }

    free((*map)->buckets);
    free(*map);
    *map = NULL;
}


const HashMapNameSpace HashMapAPI = {
    .create = createHashMap,
    .destroy = destroyHashMap,
    .put = putInHashMap,
    .get = getFromHashMap,
    .remove = removeFromHashMap
};