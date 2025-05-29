#include "controllers/KBC/keyboard.h"
#include "controllers/KBC/mouse.h"
#include "controllers/video/video.h"
#include "view/instructions_view.h"
#include "model/state.h"
#include "model/modes.h"

#ifndef _LCOM_INSTRUCTIONS_H_
#define _LCOM_INSTRUCTIONS_H_

void instructions_init();
void keyboard_instructions();
void instructions_timer_ih();
void mouse_instructions();

#endif
