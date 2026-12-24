#ifndef UTILITIES_H
#define UTILITIES_H

#include <core/structures.h>

void print(const char *s1);
int strcmp(const char* s1, const char* s2);
void init_screen();


extern int cursor_pos;
extern int buffer_pos;
extern unsigned char skip_newline; //1 byte
extern char input_buffer[80];
extern char shell_prompt[];
extern char help_response[];
extern char unknown_response[];




void init_editor_screen(uint8_t colorByte);
void updateCursorPos(int newPos);
boolean isDigit(char digit);
boolean isHex(char digit);
boolean isLetter(char c);
boolean isalnum(char c);


int atoi(const char* str);
void itoa(int num, char* buf);
uintptr_t stoh(const char* str);
int newLine(int cursor_pos);
int beginningOfLine(int cursor_pos);
void blankLine();

void clearBuf(void* ptr, size_t size);

char* token(char* str, const char delim);

void print_char(const char c);
char* ntos(uint32_t value, char* buf, uint32_t base);
void print_hex_n(unsigned int hex, int nibbles);
void print_hex8(unsigned char b);
void print_hex16(unsigned short b);
void print_hex32(unsigned int b);
void print_addr(uintptr_t addr);
void print_num(uint32_t num);
void print_byte(unsigned char b);
void print_ip(uint32_t ip);

uint16_t btol16(uint16_t big);
uint32_t btol32(uint32_t big);

uint16_t ltob16(uint16_t little);
uint32_t ltob32(uint32_t little);
#endif
