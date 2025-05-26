#ifndef _LCOM_VIEW_H_
#define _LCOM_VIEW_H_

#include <minix/sysutil.h>
#include <lcom/lcf.h>

#include "controllers/video/video.h"
#include "model/state.h"
#include "xpm/xpm.h"
#include "xpm/xpm2.h"

int set_frame_buffers(uint16_t mode);
void swap_buffers();
void draw_new_frame();

#endif
