#ifndef _REACT_MODE_H_
#define _REACT_MODE_H_
#include <lcom/lcf.h>
#include "model/modes.h"
#include "model/state.h"
#include "view/view.h"

double (random_number)(int min, int max);

void (draw_react_mode)(void);

void (react_mode_keyboard_ih)(void);
void (react_mode_mouse_ih)(void);
void (react_mode_timer_ih)(void);

