#include <mem.h>

static void nullBlock(MemoryBlock *block)
{
	block->status = 0;
	block->size = 0;
	block->base_address = NULL;
	block->n = NULL;
}


static unsigned int roundSize(unsigned int size){
	
	unsigned int x=0;

		// impl
		//

	return x;	


}


static void splitBlock(MemoryBlock* block){




}


extern void *myalloc(unsigned int sz)
{
	// check requested size != 0 and < RESERVED_MEMORY_SIZE
	MemoryBlock *block = (MemoryBlock *)absoluteBase; // might be fixed?
	if (init)
	{
		block->status = 1;
		block->allocated = 1;
		block->size = roundSize(sz);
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

	char *sec1 = (char *)myalloc(16);
	char *sec2 = (char *)myalloc(32);
	int *pin1 = (int *)myalloc(4);
	int *pin2 = (int *)myalloc(4);

	*pin2 = 12345;
	*pin1 = 67890;

	strcpy(sec1, "mysec");
	strcpy(sec2, "gazaze!");

	myfree(pin1);

	MemoryBlock *base = (MemoryBlock *)absoluteBase;
		
	printf("CASE 1:---------------------\n");
	
	while (base != NULL)
	{
		printf("-----------------------------------------------\n");
		printf("Block: \n");
		printf("status: %i\n", base->status);
		printf("allocated status: %i\n", base->allocated);
		printf("size: %i\n", base->size);
		printf("base address: 0x%x\n", base->base_address);

		base = base->n;
	}

	int* test=(int*)myalloc(8);
	*test=5;

	printf("CASE 2:-----------------------------\n");
		

	base=(MemoryBlock*)absoluteBase;
	
	while (base != NULL)
	{
		printf("-----------------------------------------------\n");
		printf("Block: \n");
		printf("status: %i\n", base->status);
		printf("allocated status: %i\n", base->allocated);
		printf("size: %i\n", base->size);
		printf("base address: 0x%x\n", base->base_address);

		base = base->n;
	}
	




	return 0;
}
