#ifndef GRAPHICS_H
#define GRAPHICS_H

//Sources:
// VGA Font Pointer - http://www.ctyme.com/intr/rb-0158.htm


#include <core/structures.h>

extern uint16_t* vbe_framebuffer;
extern uint8_t* vga_font_pointer;
extern uint16_t color_fg;
extern uint16_t color_bg;

#define WIDTH 1024
#define HEIGHT 768
#define BPP 16 //16 bits per pixel
#define COLS (WIDTH / 8) //128
#define ROWS (HEIGHT / 16) //48
#define ROW_STRIDE (COLS * 2) 
#define PITCH ((BPP/8)*WIDTH) //pitch is just bytes per row

void put_pixel_vbe(int x, int y, uint16_t color);
void draw_glyph(char c, int x, int y, uint16_t fg, uint16_t bg);


#endif
