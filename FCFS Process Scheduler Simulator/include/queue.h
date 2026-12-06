#ifndef QUEUE_H
#define QUEUE_H

typedef struct QueueNode {
    void* data;
    struct QueueNode* next;
    struct QueueNode* prev;
} QueueNode;


typedef struct Queue {
    int length;
    const int dataTypeSize;
    QueueNode* head;
    QueueNode* tail;
} Queue;


typedef struct {
    Queue* (*create)(int dataTypeSize);
    void (*destroy)(Queue** queue);

    void* (*peek)(Queue* queue);
    void* (*dequeue)(Queue* queue);
    bool (*enqueue)(Queue* queue, void* data);
    bool (*remove)(Queue* queue, QueueNode* node);
} QueueNamespace;


extern const QueueNamespace QueueApi;

#endif