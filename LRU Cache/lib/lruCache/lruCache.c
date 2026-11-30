#include <stdlib.h>
#include <string.h>

#include "lruCache.h"
#include "hashMap.h"
#include "doublyLinkedList.h"


static char* duplicateString(const char* str) {
    if(str == NULL) return NULL;

    size_t length = strlen(str);
    char* copy = (char*)malloc((length + 1) * sizeof(char));
    if(copy == NULL) return NULL;

    memcpy(copy, str, length + 1);
    return copy;
}


static LRUCache* createLRUCache(int capacity) {
    if(capacity <= 0) return NULL;

    LRUCache* cache = (LRUCache*)malloc(sizeof(LRUCache));
    if(cache == NULL) return NULL;

    cache->capacity = capacity;
    cache->queue = DoublyLinkedListAPI.create(sizeof(LRUCacheNodeMetadata));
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

    if((*cache)->queue != NULL) {
        DoublyLinkedListNode* currentNode = (*cache)->queue->head;
        while(currentNode != NULL) {
            LRUCacheNodeMetadata* metadata = (LRUCacheNodeMetadata*)currentNode->data;
            free(metadata->value);
            currentNode = currentNode->next;
        }
    }

    DoublyLinkedListAPI.destroy(&(*cache)->queue);
    HashMapAPI.destroy(&(*cache)->map);

    free(*cache);
    *cache = NULL;
}


static bool putInLRUCache(LRUCache* cache, int key, char* value) {
    if(cache == NULL || value == NULL) return false;

    char* valueCopy = duplicateString(value);
    if(valueCopy == NULL) return false;

    DoublyLinkedListNode** listNode = (DoublyLinkedListNode**)HashMapAPI.get(cache->map, key);
    if(listNode != NULL) {
        LRUCacheNodeMetadata* metadata = (LRUCacheNodeMetadata*)(*listNode)->data;
        free(metadata->value);
        metadata->value = valueCopy;
        DoublyLinkedListAPI.moveToTail(cache->queue, *listNode);
        return true;
    }

    if(cache->queue->length >= cache->capacity) {
        DoublyLinkedListNode* lruNode = cache->queue->head;
        if(lruNode != NULL) {
            LRUCacheNodeMetadata* lruMetadata = (LRUCacheNodeMetadata*)lruNode->data;
            HashMapAPI.remove(cache->map, lruMetadata->key);
            free(lruMetadata->value);
            DoublyLinkedListAPI.remove(cache->queue, lruNode);
        }
    }

    LRUCacheNodeMetadata metadata = {
        .key = key,
        .value = valueCopy
    };

    if(!DoublyLinkedListAPI.insert(cache->queue, -1, &metadata)) {
        free(valueCopy);
        return false;
    }

    if(!HashMapAPI.put(cache->map, key, &cache->queue->tail)) {
        DoublyLinkedListAPI.remove(cache->queue, cache->queue->tail);
        free(valueCopy);
        return false;
    }

    return true;
}


static char* getFromLRUCache(LRUCache* cache, int key) {
    if(cache == NULL) return NULL;

    DoublyLinkedListNode** listNode = (DoublyLinkedListNode**)HashMapAPI.get(cache->map, key);
    if(listNode == NULL || *listNode == NULL) return NULL;

    DoublyLinkedListNode* node = *listNode;
    DoublyLinkedListAPI.moveToTail(cache->queue, node);

    return ((LRUCacheNodeMetadata*)node->data)->value;
}



const LRUCacheNameSpace LRUCacheAPI = {
    .create = createLRUCache,
    .destroy = destroyLRUCache,
    .put = putInLRUCache,
    .get = getFromLRUCache
};