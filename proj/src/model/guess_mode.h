#ifndef _GUESS_MODE_H_
#define _GUESS_MODE_H_
#include <lcom/lcf.h>
#include "model/modes.h"
#include "model/state.h"
#include "view/guess_mode_view.h"
#include "utils/random.h"

void guess_mode_init();
void guess_mode_keyboard_ih();
void guess_mode_mouse_ih();
void guess_mode_timer_ih();

#endif
