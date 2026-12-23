#include <core/memory.h>
#include <core/structures.h>

//ptes only store the 4 byte physical address
//but only the top 20 bits matter, lower 12 are used for information bits
struct PageTableEntry {
	uint32_t flags;
	//0 = Present
	//1 = R/W
	//2 = User / Supervisor
	//4 = PCD
	//5 = Accessed
	//6 = Dirty
	//7 = Page Attribute Table
	//8 = Global
	//9-11 Free
	//12-31 = Physical Address
};

//10 bits index the page table, 2^10 = 1K entries
struct PageTable {
	struct PageTableEntry page_table_entries[1024];
};

struct PageDirectoryEntryDirectMapped {

};

struct PageDirectoryEntry {
	//this holds the upper 20 bit physical address of a page table
	//because each page table is 4K bytes each physical address the physical address only needs the upper 20 bits
	uint32_t flags;
	//0 = Present bit, if set page is in physical memory right now
	//1 = R/W , if bit is set then read/write otherwise read-only
	//2 = User or Supervisor, ie privilege level. if bit is set then page may be accessed by all
	//3 = PWT, controls write-through, fine to just leave as write-back i think, 1 = WT 0 = WB
	//4 = PCD, cache disable, leave off
	//5 = Accessed, dont really need this leave off
	//6 = Dirty, recall this just means whether a not a page matches what is currently on disk
	//7 = PS, if the bit is set this maps to a 4MB page, otherwise 4kb
	//8-11 = not used in 4kb mode
	//12-31 = upper 20 bit physical address of page table

	//struct PageTable page_table_list[1024];

};

struct PageDirectory {
	struct PageDirectoryEntry page_directory_entries[1024];
};
