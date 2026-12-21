
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

#define MAX_INPUT_COUNT 100000
#define MIN_INPUT_COUNT 1
#define MAX_PRODUCER_COUNT 10
#define MIN_PRODUCER_COUNT 1
#define MAX_CONSUMER_COUNT 10
#define MIN_CONSUMER_COUNT 1
#define MAX_BUFFER_CAPACITY 1000
#define MIN_BUFFER_CAPACITY 1


typedef struct BufferQueue {
    int* buffer;
    int capacity;
    int front;
    int rear;
    int count;
} BufferQueue;


BufferQueue* createBufferQueue(int capacity) {
    BufferQueue* queue = (BufferQueue*)malloc(sizeof(BufferQueue));
    if(queue == NULL) return NULL;

    queue->buffer = (int*)malloc(capacity * sizeof(int));
    if(queue->buffer == NULL) {
        free(queue);
        return NULL;
    }

    queue->capacity = capacity;
    queue->front = 0;
    queue->rear = 0;
    queue->count = 0;
    return queue;
}


bool insertInQueue(BufferQueue* queue, int value) {
    if(queue == NULL) return false;

    if(queue->count == queue->capacity) {
        return false;
    }

    queue->buffer[queue->rear] = value;
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->count++;
    return true;
}


bool removeFromQueue(BufferQueue* queue, int* value) {
    if(queue == NULL || value == NULL) return false;

    if(queue->count == 0) {
        return false;
    }

    *value = queue->buffer[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->count--;
    return true;
}


typedef struct ProducerConsumerContext {
    BufferQueue* queue;
    pthread_mutex_t mutex;
    pthread_cond_t notEmpty;
    pthread_cond_t notFull;

    int producerCount;
    int completedProducers;

    int totalConsumed;
    long long totalSum;
} ProducerConsumerContext;

ProducerConsumerContext* context;


ProducerConsumerContext* createProducerConsumerContext(int queueCapacity, int producerCount) {
    ProducerConsumerContext* context = (ProducerConsumerContext*)malloc(sizeof(ProducerConsumerContext));
    if(context == NULL) return NULL;

    context->queue = createBufferQueue(queueCapacity);
    if(context->queue == NULL) {
        free(context);
        return NULL;
    }

    if(pthread_mutex_init(&context->mutex, NULL) != 0) {
        free(context->queue->buffer);
        free(context->queue);
        free(context);
        return NULL;
    }

    if(pthread_cond_init(&context->notEmpty, NULL) != 0) {
        pthread_mutex_destroy(&context->mutex);
        free(context->queue->buffer);
        free(context->queue);
        free(context);
        return NULL;
    }

    if(pthread_cond_init(&context->notFull, NULL) != 0) {
        pthread_cond_destroy(&context->notEmpty);
        pthread_mutex_destroy(&context->mutex);
        free(context->queue->buffer);
        free(context->queue);
        free(context);
        return NULL;
    }

    context->producerCount = producerCount;
    context->completedProducers = 0;
    context->totalConsumed = 0;
    context->totalSum = 0;

    return context;
}


void freeContext(ProducerConsumerContext** context) {
    if(context == NULL || *context == NULL) return;

    pthread_mutex_destroy(&(*context)->mutex);
    pthread_cond_destroy(&(*context)->notEmpty);
    pthread_cond_destroy(&(*context)->notFull);

    free((*context)->queue->buffer);
    free((*context)->queue);

    free(*context);
    *context = NULL;
}


void produceResource(int value) {
    if(context == NULL) return;

    pthread_mutex_lock(&context->mutex);

    while(context->queue->count == context->queue->capacity) {
        pthread_cond_wait(&context->notFull, &context->mutex);
    }

    insertInQueue(context->queue, value);

    pthread_cond_signal(&context->notEmpty);

    pthread_mutex_unlock(&context->mutex);
}


bool consumeResource() {
    if(context == NULL) return false;

    pthread_mutex_lock(&context->mutex);

    while(
        context->queue->count == 0 &&
        context->completedProducers < context->producerCount
    ) {
        pthread_cond_wait(&context->notEmpty, &context->mutex);
    }

    if(
        context->queue->count == 0 &&
        context->completedProducers == context->producerCount
    ) {
        pthread_mutex_unlock(&context->mutex);
        return false;
    }

    int consumedValue;

    if(removeFromQueue(context->queue, &consumedValue)) {
        context->totalConsumed++;
        context->totalSum += consumedValue;
    }

    pthread_cond_signal(&context->notFull);

    pthread_mutex_unlock(&context->mutex);

    return true;
}


void* consumeThread() {
    while(consumeResource());
    return NULL;
}


typedef struct ProducerThreadArgs {
    int* values;
    int from;
    int to;
} ProducerThreadArgs;


void* produceThread(void* arg) {
    ProducerThreadArgs* args = (ProducerThreadArgs*)arg;

    for(int i = args->from; i < args->to; i++) {
        produceResource(args->values[i]);
    }

    pthread_mutex_lock(&context->mutex);

    context->completedProducers++;

    pthread_cond_broadcast(&context->notEmpty);

    pthread_mutex_unlock(&context->mutex);

    return NULL;
}


int main() {
    int inputCount, producerCount, consumerCount, bufferCapacity;

    if(scanf("%d %d %d %d", &inputCount, &producerCount, &consumerCount, &bufferCapacity) != 4) {
        printf("Invalid input format\n");
        return 1;
    }

    if(
        inputCount < MIN_INPUT_COUNT || inputCount > MAX_INPUT_COUNT ||
        producerCount < MIN_PRODUCER_COUNT || producerCount > MAX_PRODUCER_COUNT ||
        consumerCount < MIN_CONSUMER_COUNT || consumerCount > MAX_CONSUMER_COUNT ||
        bufferCapacity < MIN_BUFFER_CAPACITY || bufferCapacity > MAX_BUFFER_CAPACITY
    ) {
        printf("Invalid input constraints\n");
        return 1;
    }

    int* inputValues = (int*)malloc(inputCount * sizeof(int));
    if(inputValues == NULL) {
        printf("Failed to allocate memory for input values\n");
        return 1;
    }

    for(int index = 0; index < inputCount; index++) {
        if(scanf("%d", &inputValues[index]) != 1 || inputValues[index] <= 0) {
            printf("Invalid input format\n");
            free(inputValues);
            return 1;
        }
    }

    context = createProducerConsumerContext(bufferCapacity, producerCount);
    if(context == NULL) {
        printf("Failed to create ProducerConsumerContext\n");
        free(inputValues);
        return 1;
    }

    pthread_t consumers[consumerCount];

    for(int i = 0; i < consumerCount; i++) {
        pthread_create(
            &consumers[i],
            NULL,
            consumeThread,
            NULL
        );
    }

    pthread_t producers[producerCount];
    ProducerThreadArgs producerArgs[producerCount];

    for(int i = 0; i < producerCount; i++) {
        producerArgs[i].values = inputValues;
        producerArgs[i].from = (i * inputCount) / producerCount;
        producerArgs[i].to = ((i + 1) * inputCount) / producerCount;

        pthread_create(
            &producers[i],
            NULL,
            produceThread,
            &producerArgs[i]
        );
    }

    for(int i = 0; i < producerCount; i++) {
        pthread_join(producers[i], NULL);
    }

    for(int i = 0; i < consumerCount; i++) {
        pthread_join(consumers[i], NULL);
    }

    printf("Total elements consumed: %d\n", context->totalConsumed);
    printf("Sum of elements: %lld\n", context->totalSum);

    freeContext(&context);
    free(inputValues);

    return 0;
}
