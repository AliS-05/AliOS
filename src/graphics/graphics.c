#include <core/structures.h>
#include <graphics/graphics.h>

uint16_t color_fg = 0xFFFF;
uint16_t color_bg = 0x0000;

void put_pixel_vbe(int x, int y, uint16_t color){

	uint32_t pixel_offset = y * PITCH + (x * (BPP/8)) + (uint32_t)vbe_framebuffer;

	*(uint16_t*)pixel_offset = color;
}

void draw_glyph(char c, int x, int y, uint16_t fg, uint16_t bg){
	for(int r = 0; r < 16; r++){
		uint8_t row = vga_font_pointer[(uint8_t)c * 16 + r];
		for(int w = 0; w < 8; w++){
			//for each bit in each byte in the glyph, if its 1 draw pixel
			put_pixel_vbe(x + w, y + r, (row & (0x80 >> w)) ? fg : bg);
		}
	}
}
