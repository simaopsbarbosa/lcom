#ifndef __VIDEO_H
#define __VIDEO_H

#include <lcom/lcf.h>
#include "VBE_interface.h"

vbe_mode_info_t mode_info;
uint8_t* frame_buffer;

int enable_graphic_mode(uint16_t res);
int enable_text_mode();
int set_frame_buffer(uint16_t mode);

#endif /* __VIDEO_H */
