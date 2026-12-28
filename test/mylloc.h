#include <stdint.h>
void *myalloc(unsigned int bytes);
uint8_t myfree(void* ptr);
void getRef(void* ptr);
void dumpHeap();
