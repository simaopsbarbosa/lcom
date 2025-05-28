#include "controllers/KBC/keyboard.h"
#include "controllers/KBC/mouse.h"
#include "controllers/video/video.h"
#include "view/view.h"
#include "model/state.h"
#include "model/modes.h"
#include <lcom/lcf.h>

#ifndef _LCOM_GAME_OVER_MENU_H_
#define _LCOM_GAME_OVER_MENU_H_

extern int game_over_menu_selected_option;

void keyboard_game_over_menu();

#endif
