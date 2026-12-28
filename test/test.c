#include <mylloc.h>
#include <stdio.h>
#include <string.h>

int main(){
	

	char*my_little_secret=(char*)myalloc(28);
	strcpy(my_little_secret,"compilers run the world economy");
	
	int* pin_code=(int*)myalloc(4);
	*int=123456;
	
	char* secret_2=(char*)myalloc(60);
	strcpy(secret_2,"your computer is in hands of compilers developers");


	long* money=(long*)myalloc(51);
	*money=88888888;

	// dump allocations
	//
	



	// dump allocations after block is freed






	// dump allocations after re-allocated memory
	





	// dump allocations after re-allocated to new block
	


	return 0;
}
