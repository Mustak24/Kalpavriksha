#include <stdlib.h>
#include <string.h>

#include "queue.h"


static void* peekQueue(Queue* queue) {
    if(queue == NULL || queue->head == NULL) return NULL;

    return queue->head->data;
}

static bool enqueueFromQueue(Queue* queue, void* data) {
    if(queue == NULL || data == NULL) return false;

    QueueNode* node = (QueueNode*)malloc(sizeof(QueueNode));
    if(node == NULL) return false;

    node->data = malloc(queue->dataTypeSize);
    if(node->data == NULL) {
        free(node);
        return false;
    }

    memcpy(node->data, data, queue->dataTypeSize);
    node->next = NULL;
    node->prev = queue->tail;

    if(queue->tail != NULL) {
        queue->tail->next = node;
    } else {
        queue->head = node;
    }

    queue->tail = node;
    queue->length += 1;

    return true;
}


static void* dequeueFromQueue(Queue* queue) {
    if(queue == NULL || queue->head == NULL) return NULL;

    QueueNode* node = queue->head;
    void* data = node->data;

    queue->head = node->next;
    if(queue->head != NULL) {
        queue->head->prev = NULL;
    } else {
        queue->tail = NULL;
    }

    free(node);

    queue->length -= 1;
    return data;
}


static bool removeFromQueue(Queue* queue, QueueNode* node) {
    if(queue == NULL || node == NULL) return false;

    if(node->prev != NULL) {
        node->prev->next = node->next;
    } else {
        queue->head = node->next;
    }

    if(node->next != NULL) {
        node->next->prev = node->prev;
    } else {
        queue->tail = node->prev;
    }

    free(node->data);
    free(node);

    queue->length -= 1;
    return true;
}


static Queue* createQueue(int dataTypeSize) {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    if(queue == NULL) return NULL;

    memcpy(queue, &(Queue){
        .length = 0,
        .dataTypeSize = dataTypeSize,
        .head = NULL,
        .tail = NULL
    }, sizeof(Queue));

    return queue;
}


static void destroyQueue(Queue** queue) {
    if(queue == NULL || *queue == NULL) return;

    QueueNode* current = (*queue)->head;
    QueueNode* next;
    while(current != NULL) {
        next = current->next;
        free(current->data);
        free(current);
        current = next;
    }

    free(*queue);
    *queue = NULL;
}


const QueueNamespace QueueApi = {
    .create = createQueue,
    .destroy = destroyQueue,
    .peek = peekQueue,
    .dequeue = dequeueFromQueue,
    .enqueue = enqueueFromQueue,
    .remove = removeFromQueue
};