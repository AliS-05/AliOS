#ifndef PROCESS_H
#define PROCESS_H

#include <paging.h>

#define MAX_PROCESSES 32
extern struct process_t* current_process;
extern int process_count;
extern void return_from_process(void);
extern int current_process_index;

enum process_state_t {
	NEW,
	READY,
	RUNNING,
	WAITING,
	TERMINATED
};

//NOTE make sure you update the assembly struc as well if you change this, or add to the bottom of the struct
struct process_t {
	//OS information
	enum process_state_t process_state;
	uint32_t process_id;

	//memory information
	uint32_t register_states[7]; 
	uintptr_t instruction_pointer;
	uintptr_t return_address;

	//need to update this right before calling the C context switch
	uintptr_t stack_pointer;

	struct PageDirectory* process_page_directory;

	//scheduling information

	//other

	//need a pointer to the bottom of the process stack to free
	uintptr_t free_stack_pointer;
	boolean need_heap_setup;
	char args[80]; //for syscalls to wrap cmd_run(), just a filename but could be something else in the future
	uint32_t parent_id;
};


void schedule_next_process();
struct process_t* spawn_process( void (*func)(void) );
int kill_process(uint32_t pid);
void init_kernel_process();
void spawn_user_process(char* filename);
#endif
