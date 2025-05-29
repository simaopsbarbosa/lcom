#ifndef _LCOM_GAME_MENU_H_
#define _LCOM_GAME_MENU_H_

#include "controllers/KBC/keyboard.h"
#include "controllers/KBC/mouse.h"
#include "controllers/video/video.h"
#include "view/gamemode_menu_view.h"
#include "model/state.h"
#include "model/modes.h"

extern int game_menu_selected_option;

void gamemode_menu_init();
void keyboard_game_menu();
void gamemode_menu_timer_ih();
void mouse_game_menu();

#endif
