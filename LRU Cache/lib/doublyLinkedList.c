#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#include "doublyLinkedList.h"
#include "common.h"


static DoublyLinkedListNode* createDoublyLinkedListNode(void* data, int datatypeSize) {
    DoublyLinkedListNode* newNode = (DoublyLinkedListNode*)malloc(sizeof(DoublyLinkedListNode));
    if(newNode == NULL) {
        return NULL;
    }

    newNode->data = malloc(datatypeSize);
    if(newNode->data == NULL) {
        free(newNode);
        return NULL;
    }

    memcpy(newNode->data, data, datatypeSize);

    newNode->previous = NULL;
    newNode->next = NULL;
    return newNode;
}


static void destroyDoublyLinkedListNode(DoublyLinkedListNode** node) {
    if(node == NULL || *node == NULL) return;

    free((*node)->data);
    free(*node);
    *node = NULL;
}


static DoublyLinkedList* createDoublyLinkedList(int datatypeSize) {
    if(datatypeSize <= 0) return NULL;

    DoublyLinkedList* list = (DoublyLinkedList*)malloc(sizeof(DoublyLinkedList));
    if(list == NULL) return NULL;

    memcpy(
        list, 
        &(DoublyLinkedList){
            .length = 0, 
            .datatypeSize = datatypeSize, 
            .head = NULL, 
            .tail = NULL
        }, 
        sizeof(DoublyLinkedList)
    );

    return list;
}


static void destroyDoublyLinkedList(DoublyLinkedList** list) {
    if(list == NULL || *list == NULL) return;

    DoublyLinkedListNode* currentNode = (*list)->head;
    while(currentNode != NULL) {
        DoublyLinkedListNode* nextNode = currentNode->next;
        free(currentNode->data);
        free(currentNode);
        currentNode = nextNode;
    }

    free(*list);
    *list = NULL;
}


static bool unlinkDoublyLinkedListNode(DoublyLinkedList* list, DoublyLinkedListNode* node) {
    if(list == NULL || node == NULL || list->length == 0) return false;
    if(node->previous == NULL && node != list->head) return false;
    if(node->next == NULL && node != list->tail) return false;

    if(node->previous != NULL) {
        node->previous->next = node->next;
    } else {
        list->head = node->next;
    }

    if(node->next != NULL) {
        node->next->previous = node->previous;
    } else {
        list->tail = node->previous;
    }

    node->previous = NULL;
    node->next = NULL;
    list->length -= 1;
    return true;
}


static bool insertIntoDoublyLinkedList(DoublyLinkedList* list, int insertIndex, void* data) {
    if(list == NULL || data == NULL) return false;

    if(insertIndex == -1) {
        insertIndex = list->length;
    }

    if(insertIndex < 0 || insertIndex > list->length) return false;

    DoublyLinkedListNode* newNode = createDoublyLinkedListNode(data, list->datatypeSize);
    if(newNode == NULL) return false;

    if(list->length == 0) {
        list->head = newNode;
        list->tail = newNode;
        list->length += 1;
        return true;
    }
    
    if(insertIndex == 0) {
        newNode->next = list->head;
        list->head->previous = newNode;
        list->head = newNode;
        list->length += 1;
        return true;
    }
    
    if(insertIndex == list->length) {
        newNode->previous = list->tail;
        list->tail->next = newNode;
        list->tail = newNode;
        list->length += 1;
        return true;
    }

    DoublyLinkedListNode* currentNode = list->head;
    for(int index = 0; index < insertIndex; index++) {
        currentNode = currentNode->next;
    }

    newNode->previous = currentNode->previous;
    newNode->next = currentNode;

    currentNode->previous->next = newNode;
    currentNode->previous = newNode;

    list->length += 1;
    return true;
}


static bool removeFromDoublyLinkedList(DoublyLinkedList* list, DoublyLinkedListNode* node) {
    if(!unlinkDoublyLinkedListNode(list, node)) return false;

    destroyDoublyLinkedListNode(&node);
    return true;
}


static bool moveNodeToTail(DoublyLinkedList* list, DoublyLinkedListNode* node) {
    if(list == NULL || node == NULL || list->length == 0) return false;
    if(node == list->tail) return true;
    if(!unlinkDoublyLinkedListNode(list, node)) return false;

    if(list->length == 0) {
        list->head = node;
        list->tail = node;
    } else {
        node->previous = list->tail;
        list->tail->next = node;
        list->tail = node;
    }

    list->length += 1;
    return true;
}


static DoublyLinkedListNode* getFromDoublyLinkedList(DoublyLinkedList* list, int index) {
    if(list == NULL || list->length == 0) return NULL;

    index = normalizeIndex(index, list->length);
    if(index == -1) return NULL;

    if(index == 0) return list->head;
    if(index == list->length - 1) return list->tail;

    DoublyLinkedListNode* currentNode = list->head;
    for(int i = 0; i < index; i++) {
        currentNode = currentNode->next;
    }

    return currentNode;
}


const DoublyLinkedListNameSpace DoublyLinkedListAPI = {
    .create = createDoublyLinkedList,
    .destroy = destroyDoublyLinkedList,
    .insert = insertIntoDoublyLinkedList,
    .remove = removeFromDoublyLinkedList,
    .moveToTail = moveNodeToTail,
    .get = getFromDoublyLinkedList
};