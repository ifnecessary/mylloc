#include <mem.h>

static void nullBlock(MemoryBlock *block)
{
	block->status = 0;
	block->size = 0;
	block->base_address = NULL;
	block->n = NULL;
}


static unsigned int roundSize(unsigned int size){
	unsigned int x=1;
	while(x<size){
		x*=2;
	}

	return x;	

}


// problem:
// if big chunk of memory (256 bytes) is freed and then 4 byte is allocated
// 4 byte will fit into that 256 byte MemoryBlock and gets rounded to 256 bytes which is waste of 252 bytes
// when allocating memory can be splted into chunk. 4 byte for current data 252 for future
// only round allocated bytes size when remaining bytes is less than 4.

static uint8_t splitBlock(MemoryBlock* block,unsigned int sz){
	
	unsigned int og_sz=block->size;
	
	block->size=roundSize(sz);
	
	// how many bytes left for raw allocation excludng size of headers
	unsigned int carry=og_sz-(block->size+HEADER_SIZE);
	
	if(carry==0)
		return 1;

	MemoryBlock* split=(MemoryBlock*)(block->base_address+block->size);
	split->size=carry; 
	split->base_address=(char*)split+HEADER_SIZE;
	split->allocated=1;
	split->status=0;
	split->n=block->n;
	memset(split->base_address,0,carry);
	block->n=split;
		
	
	return 1;

}


extern void *myalloc(unsigned int sz)
{
	static long total_allocated_bytes=0;
	if(RESERVED_MEMORY_SIZE-total_allocated_bytes-HEADER_SIZE<roundSize(sz))
		return NULL;
	MemoryBlock *block = (MemoryBlock *)absoluteBase; 
	if (init)
	{
		block->status = 1;
		block->allocated = 1;
		block->size = roundSize(sz);
		block->base_address = (char *)absoluteBase + HEADER_SIZE;
		block->n = NULL;
		memset(block->base_address, 0, sz);
		init = false;
		total_allocated_bytes+=HEADER_SIZE+roundSize(sz);
		return block->base_address;
	}
	
	while (true)
	{
		// checking if any freed block is available
		if (block->status == 0 &&
			block->allocated == 1 &&
			block->size >= sz)
		{

			block->status=1;
			splitBlock(block,sz);
			total_allocated_bytes+=HEADER_SIZE+roundSize(sz);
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

extern void dumpHeap(){
	MemoryBlock* heapBlock=(MemoryBlock*)absoluteBase;
	int count=1;
	while(heapBlock){
		printf("-----------------Block %i----------------------\n",count);

		printf("Status: %i\n",heapBlock->status);
		printf("Size: %u\n",heapBlock->size);
		printf("address: 0x%08X",heapBlock->base_address);
		printf("Reference count: %i\n",heapBlock->refC);
		count++;
		heapBlock=heapBlock->n;


	}
	
	

}


extern uint8_t myfree(void *ptr)
{

	MemoryBlock *block = (MemoryBlock *)((uint64_t)(ptr)-HEADER_SIZE);
	if(block->refC > 1)
		return 0;
	block->status = 0;
	block->refC=0;
	memset(block->base_address, 0, block->size);
	return 1;
};

void __attribute__((constructor)) on_load()
{
	absoluteBase = mmap(NULL, RESERVED_MEMORY_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);


}


