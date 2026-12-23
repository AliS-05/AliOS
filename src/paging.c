#include <paging.h>


//1. set up page directory
//2. set up page tables
//3. identity map important areas of memory

void init_page_tables(){
	struct PageTable* page_table = (struct PageTable*)0x101000;
	//I want to page 0x100000 - 0xF000 0000, which is 983023 page tables
	//for all the way to 0xFFFF FFFF use 0xF FFFF page tables
	for(uint32_t t = 0; t < 1024; t++){
		for(uint32_t i = 0; i < 1024; i++){
			page_table[t].page_table_entries[i].flags = ((t * 1024 + i) * 4096) | 0x1;
		}
	}
	return;
}

void init_page_directory(){
	struct PageDirectory* page_directory = (struct PageDirectory*)0x100000;

	for(uint32_t i = 0; i < 1024; i++){
		//using 0x10'0000 as a base address, the page directory will take 4kb so page tables start at 0x101000
		// or that address with 1 to set to R/W
		page_directory->page_directory_entries[i].flags = (0x101000 + i * 4096) | 0x3;
	}
	return;
}

int init_paging() {
	init_page_directory();
	init_page_tables();
	return;
}
