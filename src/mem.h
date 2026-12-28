#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/mman.h>



typedef struct MemoryBlock
{
    uint8_t status; // 1 = allocated, 0 = freed
    unsigned int size; // raw size
    char *base_address;
    struct MemoryBlock *n;
    struct MemoryBlock *p;
    int adjacentFreeSize; // if not adjacent free == -1 
    int refC;
} MemoryBlock;

#define HEADER_SIZE (sizeof(MemoryBlock))
#define RESERVED_MEMORY_SIZE 128000
static bool init = true;
static void *absoluteBase;
void *myalloc(unsigned int);
uint8_t myfree(void *);
void getRef(void *);
