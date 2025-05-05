#ifndef _DISPLAY_H_
#define _DISPLAY_H_

#include <lcom/lcf.h>
#include <machine/int86.h>
#include "VBE.h"

int (set_graphic_mode)(uint16_t mode);

int (set_text_mode)();

int (set_frame_buffer)(uint16_t mode);

int (parse_color)(uint32_t color, uint32_t* new_color);

int (draw_pixel)(uint16_t x, uint16_t y, uint32_t color);

int (draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);

uint32_t (direct_mode)(int i, int j, uint8_t step, uint32_t first);

uint32_t (set_red)(uint32_t first);

uint32_t (set_green)(uint32_t first);

uint32_t (set_blue)(uint32_t first);

uint32_t (indexed_mode)(int i, int j, uint8_t step, uint32_t first, uint8_t no_rectangles);

int (print_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y);

#endif
