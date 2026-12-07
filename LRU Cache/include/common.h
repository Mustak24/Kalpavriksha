#ifndef COMMON_UTILS_H
#define COMMON_UTILS_H

#include <stdbool.h>
#include <stddef.h>

#define INPUT_BUFFER_SIZE 1024

#define STRINGIFY_IMPL(value) #value
#define STRINGIFY(value) STRINGIFY_IMPL(value)


void clearInputBuffer(void);
int normalizeIndex(int index, int length);

char* readLine(size_t* resultLineLength);

bool parseInteger(const char* str, int* result);

#endif