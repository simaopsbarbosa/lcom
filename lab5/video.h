#ifndef __VIDEO_H
#define __VIDEO_H

#include "VBE_interface.h"
#include <lcom/lcf.h>

int enable_graphic_mode(uint16_t res);
int get_frame_buffer(uint16_t mode);
uint32_t get_normalized_color(uint32_t color);
int vg_draw_pixel(uint16_t x, uint16_t y, uint32_t color);
int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);
int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);
uint32_t get_red_component(uint32_t color);
uint32_t get_green_component(uint32_t color);
uint32_t get_blue_component(uint32_t color);
int vg_draw_xpm(xpm_map_t xpm, uint16_t x, uint16_t y);


#endif /* __VIDEO_H */
