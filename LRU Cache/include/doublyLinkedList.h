#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <stdbool.h>

typedef struct DoublyLinkedListNode {
    void* data;
    struct DoublyLinkedListNode* previous;
    struct DoublyLinkedListNode* next;
} DoublyLinkedListNode;


typedef struct {
    int length;
    const int datatypeSize;
    DoublyLinkedListNode* head;
    DoublyLinkedListNode* tail;
} DoublyLinkedList;


typedef struct {
    DoublyLinkedList* (*create)(int datatypeSize);
    void (*destroy)(DoublyLinkedList** list);

    bool (*insert)(DoublyLinkedList* list, int position, void* data);
    bool (*remove)(DoublyLinkedList* list, DoublyLinkedListNode* node);
    bool (*moveToTail)(DoublyLinkedList* list, DoublyLinkedListNode* node);
    DoublyLinkedListNode* (*get)(DoublyLinkedList* list, int index);
} DoublyLinkedListNameSpace;

extern const DoublyLinkedListNameSpace DoublyLinkedListAPI;

#endif