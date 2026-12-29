#include <core/structures.h>
#include <core/commands.h>
#include <core/utilities.h>
#include <core/string.h>
#include <core/memory.h>
#include <fs/io.h>
#include <fs/ata.h>
#include <fs/fs.h>
#include <networking/networking.h>
#include <networking/packetHandling.h>
#include <processes.h>
#include <fs/fat16.h>

void print_welcome_banner() {
	print("\n");
	print("  ========================================\n");
	print("             A L I   O S   v1.0          \n");
	print("  ========================================\n");
	print("\n");
	print("  - x86 Assembler\n");
	print("  - FAT16 Filesystem\n");
	print("  - Text Editor\n");
	print("  - Snake written in assembly!\n");
	print("\n");
	print("  Type 'help' to see a list of all the commands!\n");
	print("\n");
}

void process_test(void){
	//struct process_t* p1 = spawn_process(process_test);
	//struct process_t* p2 = spawn_process(process_test);
	//for(int i = 0; i < 100000000; i++){
	//	continue;
	//}
	//kill_process(1);


	volatile int check = 50;
	volatile int* mem = (volatile int*)0x2000000;
	*mem = current_process->process_id;
	while(check){
		print("Hello from process: ");
		print_num(current_process->process_id);
		print(" Iter: ");
		print_num(check);
		print("\n");
		

		print("mem: ");
		print_num(*mem);
		print("\n");
		check--;
		//__asm__ volatile ("int $0x80" : : "a" (4) : "memory");
	}
	return;
}

extern void kernel_main(){
	init_networking();
	print_welcome_banner();

	//struct process_t* p1 = spawn_process(process_test);
	//struct process_t* p2 = spawn_process(process_test);
	//for(int i = 0; i < 100000000 / 3; i++){
	//	continue;
	//}
	//kill_process(1);

	print(shell_prompt);
}
