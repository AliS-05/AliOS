#include <paging.h>
#include <core/utilities.h>

uint32_t frame_number = 0;
uint32_t base_physical_address = 0x1000000;

void init_page_tables(){
	struct PageTable* page_table = (struct PageTable*)0x101000;

	uint32_t t;
	uint32_t i;
	//page tables 0 - 3 identity map the first 4096 page tables, 4096 page tables map 4K pages, 4K * 4K = 16M = 0x100 0000
	for(t = 0; t < 4; t++){
		for(i = 0; i < 1024; i++){
			page_table[t].page_table_entries[i].flags = ((t * 1024 + i) * 4096) | 0x3;
		}
	}

	//ok i got it, for the middle portion we need 0xF000 0000 - 0x100 0000 bytes = 0xEF00 0000 bytes to be mapped in page tables
	// -> 0xEF00 0000 / 0x1000 (4096 bytes in a page) = 0xE F000 pages needed, -> 0xE F000 / 0x400 (pages in a page table) === 0x3BC page tables

	for(t = 4; t < (0x3BC + 0x4); t++){
		for(i = 0; i < 1024; i++){
			page_table[t].page_table_entries[i].flags = 0;
		}
	}
	
	//verify, starting at 0x3C0 address will be -> 0x3C0 * 0x400 * 0x1000 === 0xF000 0000, perfect
	for(t = 0x3C0; t < 0x400; t++){
		for(i = 0; i < 1024; i++){
			page_table[t].page_table_entries[i].flags = ((t * 1024 + i) * 4096) | 0x3;
		}
	}

	return;
}

void init_page_directory(){
	struct PageDirectory* page_directory = (struct PageDirectory*)0x100000;

	for(uint32_t i = 0; i < 1024; i++){
		//using 0x10 0000 as a base address, the page directory will take 4kb so page tables start at 0x101000
		// or that address with 3 to set to R/W and supervisor privilige level
		page_directory->page_directory_entries[i].flags = (0x101000 + i * 4096) | 0x3;
	}
	return;
}


void init_paging() {
	init_page_directory();
	init_page_tables();
	return;
}

uint32_t next_frame(){
	return base_physical_address + (frame_number++ * 4096);
}

void allocate_physical_frame(uint32_t error_code){
	//read address from cr2 register
	uint32_t addr;
	__asm__ volatile ("mov %%cr2, %0" : "=r" (addr));
	
	//high 10 bits
	uint16_t directory_index = addr >> 22;
	//mid 10 bits
	uint16_t page_table_index = (addr >> 12) & 0x3FF;
	//bottom 12 bits
	uint16_t offset = addr | 0x00000FFF;


	struct PageDirectory* page_directory = (struct PageDirectory*)0x100000;

	struct PageTable* page_table = (struct PageTable*)((page_directory->page_directory_entries[directory_index].flags) & 0xFFFFF000);
	
	uint32_t physical_base = next_frame();
	print("From Page Fault Handler: Allocated Virtual Address { ");
	print_addr(addr);
	print(" } Physical Address { ");
	print_addr(physical_base);
	print(" }\n");

	page_table->page_table_entries[page_table_index].flags = physical_base | 0x7; //present, r/w, user

	return;
}


void handle_page_fault(uint32_t error_code){
	print_num(error_code);
	allocate_physical_frame(error_code);
	return;
}
