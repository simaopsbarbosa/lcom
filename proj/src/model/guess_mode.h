#ifndef _GUESS_MODE_H_
#define _GUESS_MODE_H_
#include <lcom/lcf.h>
#include "model/modes.h"
#include "model/state.h"
#include "view/view.h"
#include "utils/random.h"

void guess_mode_keyboard_ih(void);
void guess_mode_mouse_ih(void);
void guess_mode_timer_ih(void);

#endif
