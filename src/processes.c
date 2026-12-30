#include <core/structures.h>
#include <processes.h>
#include <core/memory.h>
#include <core/utilities.h>
//so what actually needs to happen when a process is created
// 1. need a new page directory to load into CR3
// 2. page directory needs to be initalized to 0, then allocate_frame to get the physical address of the page table THEN initalize the single page table entry.
// but ill need to use the error code or something to figure out whether or not its even a page table i need to create

int current_process_index = 0;
struct process_t global_process_array[MAX_PROCESSES] = {0}; //32 max processes
struct process_t* current_process = &global_process_array[0];
int process_count = 1;


//round robin scheduling
void schedule_next_process(){
	// if there is a hole like 1: process, 2: no process, 3: process, we dont want to waste a context switch to "process" 2
	//if(process_count == 1)
	//	return;
	do{
		current_process_index = (current_process_index + 1) % MAX_PROCESSES;
	} while(global_process_array[current_process_index].stack_pointer == 0);

	current_process = &global_process_array[current_process_index];
	return;
}



struct process_t* spawn_process( void (*start_function_address)(void) ) {

	if(process_count == MAX_PROCESSES){
		print("Process Limit Reached... Process Not Created\n");
		return NULL;
	}

	static uint32_t process_id_tracker = 1;
	struct process_t new_process;
	new_process.process_state = NEW;
	new_process.process_id = process_id_tracker++;
	new_process.instruction_pointer = (uintptr_t)start_function_address;
	
	new_process.return_address = (uintptr_t)return_from_process;
	new_process.need_heap_setup = true;

	//set up process stack
	uint8_t* bottom_of_stack = (uint8_t*)kmalloc(4096 * 8);
	new_process.free_stack_pointer = (uintptr_t)bottom_of_stack;
	//pointer to top of stack
	uint32_t* process_stack = (uint32_t*)&bottom_of_stack[4096 * 8];
	
	process_stack[-1] = new_process.return_address;
	//eflags magic number = bit 1, bit 9 to set interrupts
	process_stack[-2] = 0x202; //eflags
	process_stack[-3] = 0x8; //cs
	process_stack[-4] = (uint32_t)new_process.instruction_pointer; //eip
	
	//iretd pops 3 items off the stack
	new_process.stack_pointer = (uintptr_t)&process_stack[-4];
	
	//page directory
	new_process.process_page_directory = (struct PageDirectory*)k_aligned_malloc(sizeof(struct PageDirectory), 4096);
	
	memset(new_process.process_page_directory, 0, sizeof(struct PageDirectory));

	//copy the identity mapped regions of memory
	struct PageDirectory* kernel_dir = (struct PageDirectory*)0x100000;
	for(int i = 0; i < 1024; i++){
		if(i < 4 || i >= 0x3C0){
			new_process.process_page_directory->page_directory_entries[i].flags = kernel_dir->page_directory_entries[i].flags;
		}
	}

	//add process to global array
	int slot;
	for(slot = 1; slot < MAX_PROCESSES; slot++){
		if(global_process_array[slot].stack_pointer == 0){
			memcpy(&global_process_array[slot], &new_process, sizeof(struct process_t));
			break;
		}
	}
	if(slot == 32){
		print("Max Processes Reached, process not spawned\n");
		return NULL;
	}
	process_count++;
	


	return &global_process_array[slot];
}

int kill_process(uint32_t pid){
	if(pid == 0){
		print("Attempting to kill kernel... killing process\n");
		kill_process(current_process->process_id);
		return -1;
	}
	for(struct process_t* p = &global_process_array[1]; p < &global_process_array[MAX_PROCESSES]; p++){
		if(p->process_id == pid){
			free((void*)p->process_page_directory);
			free((void*)p->free_stack_pointer);

			memset((void*)p, 0, sizeof(struct process_t));
			p->process_state = TERMINATED;
			process_count--;
			return 0;
		}
	}
	return -1;
}

void init_kernel_process() {
	struct process_t* kernel_process = &global_process_array[0];
	kernel_process->process_page_directory = (struct PageDirectory*)0x100000;
	kernel_process->need_heap_setup = true;
	return;

	struct process_t new_process;
	new_process.process_state = READY;
	new_process.process_id = 0;
	//new_process.instruction_pointer = (uintptr_t)start_function_address;
	
	//new_process.return_address = return_from_process;

	//process_stack[-1] = new_process.return_address;
	////eflags magic number = bit 1, bit 9 to set interrupts
	//process_stack[-2] = 0x202; //eflags
	//process_stack[-3] = 0x8; //cs
	//process_stack[-4] = (uint32_t)new_process.instruction_pointer; //eip
	
	//iretd pops 3 items off the stack
	//new_process.stack_pointer = (uintptr_t)&process_stack[-4];
	
	//page directory
	new_process.process_page_directory = (struct PageDirectory*)0x100000;
	memcpy(&global_process_array[0], &new_process, sizeof(struct process_t));
	return;
}
