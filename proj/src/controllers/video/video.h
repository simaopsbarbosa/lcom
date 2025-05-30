#ifndef _LCOM_VIDEO_H_
#define _LCOM_VIDEO_H_

#include "VBE_interface.h"
#include <lcom/lcf.h>
#include "utils/sprite.h"

vbe_mode_info_t mode_info;

int enable_graphic_mode(uint16_t res);
int get_frame_buffer(uint16_t mode, uint8_t** frame_buffer);
int video_draw_pixel(uint16_t x, uint16_t y, uint32_t color, uint8_t* frame_buffer);
int video_draw_hline(uint16_t x, uint16_t y, uint16_t len, uint32_t color, uint8_t* frame_buffer);
int video_draw_rectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color, uint8_t* frame_buffer);
int video_draw_xpm(struct Sprite sprite, uint16_t x, uint16_t y, uint8_t* frame_buffer);
int video_draw_char(uint16_t x, uint16_t y, char c, uint32_t color, uint8_t* frame_buffer, uint8_t scale);
int video_draw_text(uint16_t x, uint16_t y, uint32_t color, char* text, uint8_t* frame_buffer, uint8_t scale);
int video_draw_centered_text(uint16_t y, uint32_t color, char* text, uint8_t* frame_buffer, uint8_t scale);


#endif /* _LCOM_VIDEO_H_ */
