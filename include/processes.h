#ifndef PROCESS_H
#define PROCESS_H

#include <core/paging.h>

enum process_state_t {
	NEW,
	READY,
	RUNNING,
	WAITING,
	TERMINATED
};

struct process_t {
	//OS information
	enum process_state_t process_state;
	uint32_t process_id;

	//memory information
	//registers will be stored on the processes stack with pushad in the software interrupt
	//uint32_t register_states[8]; 
	//and the instruction pointer will be restored with iretd
	//uintptr_t instruction_pointer;
	
	//need to update this right before calling the C context switch
	uintptr_t stack_pointer;
	struct PageDirectory* process_page_directory;

	//scheduling information
};


#endif
