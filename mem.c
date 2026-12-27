#include <mem.h>

static void nullBlock(MemoryBlock *block)
{
	block->status = 0;
	block->size = 0;
	block->base_address = NULL;
	block->n = NULL;
}

extern void *myalloc(unsigned int sz)
{
	// check requested size != 0 and < RESERVED_MEMORY_SIZE
	MemoryBlock *block = (MemoryBlock *)absoluteBase; // might be fixed?
	if (init)
	{
		block->status = 1;
		block->allocated = 1;
		block->size = sz;
		block->base_address = (char *)absoluteBase + HEADER_SIZE;
		block->n = NULL;
		memset(block->base_address, 0, sz);
		init = false;
		return block->base_address;
	}

	while (true)
	{
		// checking if any freed block is available
		if (block->status == 0 &&
			block->allocated == 1 &&
			block->size >= sz)
		{

			block->status = 1;
			return block->base_address;
		}

		// if block->n is NULL, it is last MemoryBlock.
		if (block->n == NULL)
			break;
		block = (MemoryBlock *)(block->n);
	}

	// no freed block is available. allocating new block
	MemoryBlock *last = block;
	MemoryBlock *newBlock = (MemoryBlock *)((uint64_t)last + HEADER_SIZE + last->size);
	newBlock->status = 1;
	newBlock->allocated = 1;
	newBlock->size = sz;
	newBlock->base_address = (char *)newBlock + HEADER_SIZE;
	memset(newBlock->base_address, 0, newBlock->size);
	newBlock->n = NULL;
	last->n = (MemoryBlock *)newBlock;

	return newBlock->base_address;
}

extern void myfree(void *ptr)
{

	MemoryBlock *block = (MemoryBlock *)((uint64_t)(ptr)-HEADER_SIZE);
	block->status = 0;
	memset(block->base_address, 0, block->size);
};

int main(void)
{
	absoluteBase = mmap(NULL, RESERVED_MEMORY_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

	int *p1 = (int *)myalloc(16);

	int *p2 = (int *)myalloc(32);

	printf("p1: %lu\n", p1);

	printf("p2: %lu\n", p2);

	*p1 = 86;
	*p2 = 45;
	printf("p1 value: %i ---- p2 value: %i\n", *p1, *p2);

	myfree(p1);
	myfree(p2);

	printf("p1 value: %i ---- p2 value: %i\n", *p1, *p2);

	return 0;
}
