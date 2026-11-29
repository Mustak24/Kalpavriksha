#include <stdlib.h>
#include <string.h>

#include "lruCache.h"
#include "hashMap.h"
#include "doublyLinkedList.h"


static LRUCache* createLRUCache(int capacity) {
    LRUCache* cache = (LRUCache*)malloc(sizeof(LRUCache));
    if(cache == NULL) return NULL;

    cache->capacity = capacity;
    cache->queue = DoublyLinkedListAPI.create(sizeof(LRUCacheNodeMetadata*));
    cache->map = HashMapAPI.create(capacity, sizeof(DoublyLinkedListNode*));

    if(cache->queue == NULL || cache->map == NULL) {
        DoublyLinkedListAPI.destroy(&cache->queue);
        HashMapAPI.destroy(&cache->map);
        free(cache);

        return NULL;
    }

    return cache;
}


static void destroyLRUCache(LRUCache** cache) {
    if(cache == NULL || *cache == NULL) return;

    DoublyLinkedListAPI.destroy(&(*cache)->queue);
    HashMapAPI.destroy(&(*cache)->map);

    free(*cache);
    *cache = NULL;
}


static bool putInLRUCache(LRUCache* cache, int key, char* value) {
    if(cache == NULL || value == NULL) return false;

    DoublyLinkedListNode** listNode = (DoublyLinkedListNode**)HashMapAPI.get(cache->map, key);
    if(listNode != NULL) {
        memcpy((*listNode)->data, &value, sizeof(char*));
        return true;
    }

    if(cache->queue->length >= cache->capacity) {
        LRUCacheNodeMetadata** nodeMetadata = (LRUCacheNodeMetadata**)DoublyLinkedListAPI.get(cache->queue, 0);

        HashMapAPI.remove(cache->map, (*nodeMetadata)->key);
        DoublyLinkedListAPI.remove(cache->queue, 0);
    }

    DoublyLinkedListAPI.insert(
        cache->queue, 
        -1, 
        &(LRUCacheNodeMetadata){
            .key = key, .value = value
        }
    );

    HashMapAPI.put(cache->map, key, cache->queue->tail);

    return true;
}


static char* getFromLRUCache(LRUCache* cache, int key) {
    if(cache == NULL) return NULL;

    DoublyLinkedListNode** listNode = (DoublyLinkedListNode**)HashMapAPI.get(cache->map, key);
    if(listNode == NULL) return NULL;

    DoublyLinkedListAPI.insert(
        cache->queue, 
        -1, 
        (*listNode)->data
    );
    
    DoublyLinkedListAPI.remove(cache->queue, *listNode);

    HashMapAPI.put(cache->map, key, cache->queue->tail);

    return (char*)(*listNode)->data;
}



const LRUCacheNameSpace LRUCacheAPI = {
    .create = createLRUCache,
    .destroy = destroyLRUCache,
    .put = putInLRUCache,
    .get = getFromLRUCache
};