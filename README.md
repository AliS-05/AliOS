# *AliOS* 
A minimal x86 operating system built from scratch in C and assembly, featuring an x86 assembler, FAT16 filesystem, text editor, and network stack for writing, running programs, and interacting with other machines on your network entirely within the OS.
## Features
### Main Features

- Custom Bootloader - x86 bootloader written in assembly
- Protected Mode Kernel - 32-bit kernel in C
- Keyboard Driver - PS/2 keyboard scancodes to ascii 
- Memory Management - Custom malloc, realloc, and free implementation
- ATA Disk Driver - Reads and writes sectors
- FAT16 Filesystem
- 32-bit x86 Assembler
- E1000 Network Adapter Driver + Network Stack

### Filesystem

*FAT16 Implementation* 
- Read, write, create, and delete files
- Create and delete directories. 
- Load and run binary programs from disk

### Dev Tools

*Text Editor* - Vim based editor (normal/insert/command modes)

<img width="330" height="80" alt="image" src="https://github.com/user-attachments/assets/08592556-5f4b-44bb-8410-adc4d0cbf695" />

- Write and edit files inside of the OS
- Navigation with hjkl keys
- Save with :wq, quit with :q

### x86 Assembler:
- Two-pass assembler built into the shell 
- Write assembly code in the editor
- Assemble into machine code
- Run generated binaries
- Support eax, ebx, ecx, edx, esi, edi, ebp, esp
- Supports memory dereferencing but **NOT** offsets (\[eax\] is fine but not \[eax+4\]) (and only for eax, ebx, ecx, edx)
- Supports labels : `myLabel:` 

No variables / data section, use memory pointers or push & pop
Ex
```asm
mov eax, 0x300000
mov [eax], 0x12345678 ;(store an int in memory)
add [eax], 5
```

#### Supported Instructions
- `mov` : `mov eax, 99`
- `add` : `add eax, 2`
- `sub` : `sub eax, 2`
- `cmp` : `cmp [ebx], 5`
- `je`  : `je myLabel`
- `jne` : `jne myLabel`
- `push`: `push ecx`
- `pop` : `pop edx`
- `jmp` : `jmp myLabel`
- `call` : `call fibonacci`
- `ret` : `ret`
- `nop` : `nop`

**NOTE** esi, edi, ebp must be pushed and popped since they are callee-saved registers. Shell will crash otherwise, even if the program runs successfully.

#### Example Program
Here is a program that uses multiple registers, memory dereferencing, labels, loops, and comparisons to paint the screen all red.

<img width="197" height="262" alt="image" src="https://github.com/user-attachments/assets/915b02e3-2bf6-4ed4-90c7-210eb92b2331" />

And the results:

<img width="721" height="465" alt="image" src="https://github.com/user-attachments/assets/1233b862-8fbc-4bcb-81e1-4115c6693073" />


#### Variables

The assembler now supports named variables using `db` and `dq` directives, with automatic address resolution through the symbol table.

- Declare variables using `myVar db 99`.
- Reference variable addresses directly with `mov eax, myVar`.
- Dereference variables using `mov eax, [myVar]`.
- Variables can be declared alongside instructions without requiring a separate `.data` section.
- Note that although a `.data` section is NOT supported, you should define all variables at the end of the program so the CPU doesn't try to execute data binary as instructions.

**Example:**

```asm
mov eax, [myVar]
ret

myVar db 99
db 0
db 0
db 0
```

This program loads the value `99` from memory into EAX and returns it to the shell.

**Note:** `mov eax, [myVar]` reads 4 bytes because EAX is a 32-bit register. When using `db`, ensure enough bytes are allocated for the intended memory access.

#### System Calls

AliOS now supports software interrupts through `int 0x80`, allowing assembly programs to invoke kernel functions directly.

- Uses interrupt vector `0x80`
- Follows a register-based calling convention inspired by Linux.
- `eax` specifies the system call number.
- Other general-purpose registers are used to pass arguments.
- Allows programs assembled and executed entirely within AliOS to interact with kernel functionality.

##### Example: Hello World

```asm
mov eax, 1
mov ebx, myStr
int8 0x80
ret

myStr db 72
db 69
db 76
db 76
db 79
db 10
db 0
```
Yes you must manually type the ascii byte by byte.
This program passes the address of a null-terminated string through `ebx` and invokes system call `1` to print `HELLO` to the terminal.

|  Function   |  eax   | Arguments |
|-------------|--------|-----------|
| Print String| `1`    | `ebx` holds a pointer to the *null-terminated* string |

Additional system calls are planned to expose more kernel functionality to user-written assembly programs.

### E1000 Driver + Network Stack: 

**Requires Setup Script, see "Build and Run"**
- Sends ARP requests and handles ARP replies, storing IP + MAC address combinations in a vector
- ICMP, ping machines on the subnet and outside of the subnet. Also replies to ping requests
- UDP, send and receive UDP packets. Demultiplexes based on incoming port.
- DNS, allows you to ping domains such as google.com, storing resolved IP addresses in a resolution table.
- TFTP, allows you to transfer files from a TFTP server to the OS.
- DHCP, dynamically receives IP addresses from a DHCP server running on the host machine.
  
### Game


*Snake* - It's Snake but written in x86 assembly

Use `run snake   .bin` (snake<space><space><space>)

<img width="731" height="468" alt="image" src="https://github.com/user-attachments/assets/8c59f2ab-c269-4c80-bbca-590dc928c638" />


### Shell Commands

*Filesystem*:
**NOTE** filenames must be padded to 8 bytes and extension 3 bytes.
Type all filesystem commands with spaces to pad if needed and do not exceed 8.3
Example: `write hello<space><space><space>.txt hello world!` 

- `ls` - Lists files
- `write <file.ext> <data>` - Create file with data
- `read <file.ext> <bytes>` - Read file contents
- `del <file.ext>` - Delete file
- `edit <file.ext>` - Open text editor
- `mkdir [path/] <dirname>` - Create a new directory
- `rmdir [path/] <dirname>` - Recursively deletes a directory
- `pwd` - Prints working directory
- `cd <dirname> ` - Changes Directory

*Execution*:

- `run <file.ext>` - Execute binary program
- `assemble <file.asm>` - Assemble x86 code to asoutput.exe


*Utilities*:


- `echo <text>` - Print text
- `calc <expression>` - Simple calculator
- `hexdump <addr> <size>` - Memory dump (default: 0x100000, 256 bytes)
- `color <num>` - Change screen color (0-255)
- `clear` - Clear screen
- `reboot` - Restart system
- `help` - Show all commands

*Networking*:
- `ping <ip|domain name>` - Ping an IP or Domain Name
- `tftp <ip> <filename>` - Downloads a file from a tftp server (Use 10.0.2.1 to download from a tftp on your host machine)
- `ipconfig` - Prints your dynamically allocated IP address
  
## *Prerequisites*

- nasm - Assembler
- gcc - C compiler
- make - Build system
- qemu-system-x86_64 - Emulator

### *Build & Run*
```bash
gcc mkFAT16.c -o mkfat
./mkfat           # Create disk image 
sudo bash slirp_tap_setup.sh # Set up tap0 bridge for networking (uses nft and adds a network rule. Make sure this doesnt mess up anything you need)

#if you want to test out tftp you must run a tftp server on the host machine using something like `tftpd-hda`
`sudo dnsmasq -d --interface=br0 --bind-interfaces --dhcp-range=10.0.2.50,10.0.2.100,12h`

#if you want dhcp you must also run a dhcp server using something like `dnsmasq`
`sudo dnsmasq -d --interface=br0 --bind-interfaces --dhcp-range=10.0.2.50,10.0.2.100,12h`


make run          # Boot in QEMU
```


## Planned
- Includes for the assembler
- Debugger


## What I Learned
What started as a simple project to learn x86 assembly 
turned into an amazing project over the course of 2 months.
I genuinely learned so much in such a short period of time.
Of course I have a much more intimate understanding of how
the computer actually functions and in turn am now a better 
programmer, but more specifically many things that once seemed like pure magic no longer seem so unfathomable.
For example, software interacting with hardware
and driver code. It might sound obvious but hardware is 
made to be interacted with software. Crazy right? 
But that's not really something you can truly grasp until
you interact with the manuals yourself I guess. At least I
didn't. If you're interested in doing something similar to
this project, the best advice I could give is to just get 
started. I literally didn't know a single bit of assembly
syntax other than mov and rax. And I ended up writing my own
bootloader, keyboard driver, and snake game all in assembly. 

After taking a few months break, I've come back and added many new features.
Including upgrading the filesystem, assembler, keyboard driver, allowing for scrolling in the terminal,
command history, improving the text editor, and even introducing a featureful network stack.
