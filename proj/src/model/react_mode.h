#ifndef _REACT_MODE_H_
#define _REACT_MODE_H_
#include <lcom/lcf.h>
#include "controllers/KBC/mouse.h"
#include "model/modes.h"
#include "model/state.h"
#include "view/view.h"
#include "utils/random.h"

void react_mode_init(void);
void react_mode_keyboard_ih(void);
void react_mode_mouse_ih(void);
void react_mode_timer_ih(void);

#endif
