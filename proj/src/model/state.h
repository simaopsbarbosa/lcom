#ifndef _LCOM_STATE_H_
#define _LCOM_STATE_H_

#include <minix/sysutil.h>
#include <lcom/lcf.h>

#include "controllers/KBC/keyboard.h"
#include "controllers/KBC/mouse.h"
#include "controllers/video/video.h"
#include "view/view.h"

typedef enum {
    RUNNING,
    EXIT,
} GameState;

int init_state();
void update_timer_state();
void update_keyboard_state();
void update_mouse_state();
char scancode_to_char(uint8_t scancode);

#endif
