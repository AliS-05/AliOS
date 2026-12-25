#include <core/structures.h>
#include <processes.h>
#include <core/memory.h>
//so what actually needs to happen when a process is created
// 1. need a new page directory to load into CR3
// 2. page directory needs to be initalized to 0, then allocate_frame to get the physical address of the page table THEN initalize the single page table entry.
// but ill need to use the error code or something to figure out whether or not its even a page table i need to create

process_t current_process;

void schedule_next_process(uintptr_t stack_ptr){
	current_process.stack_pointer = stack_ptr;
	return;
}


void spawn_process() {
	static uint32_t process_id_tracker = 0;
	struct process_t new_process;
	
	new_process.process_state = NEW;
	new_process.process_id = process_id_tracker++;
	
	new_process.process_page_directory = (struct PageDirectory*)aligned_malloc(sizeof(struct PageDirectory), 4096);
	
	memset(&new_process.process_page_directory, 0, sizeof(struct PageDirectory));

	return;
}

