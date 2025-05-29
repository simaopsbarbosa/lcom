#ifndef _LCOM_VIEW_H_
#define _LCOM_VIEW_H_

#include <minix/sysutil.h>
#include <lcom/lcf.h>

#include "utils/sprite.h"
#include "controllers/video/video.h"
#include "model/state.h"
#include "model/modes.h"
#include "xpm/background.h"
#include "xpm/buttons.h"
#include "xpm/logo.h"
#include "xpm/cursor.h"

extern uint8_t *main_frame_buffer;
extern uint8_t *secondary_frame_buffer;
extern uint8_t *drawing_frame_buffer;
extern uint32_t frame_buffer_size;

extern struct Sprite background;
extern struct Sprite logo;
extern struct Sprite button;
extern struct Sprite button_hovered;

int set_frame_buffers(uint16_t mode);
void swap_buffers();
void view_init();
void destroy_xpms();

#endif
