#include "controllers/KBC/keyboard.h"
#include "controllers/KBC/mouse.h"
#include "controllers/video/video.h"
#include "view/player_menu_view.h"
#include "model/state.h"
#include "model/modes.h"

#ifndef _LCOM_PLAYER_MENU_H_
#define _LCOM_PLAYER_MENU_H_

extern int player_menu_selected_option;

void player_menu_init();
void keyboard_player_menu();
void mouse_player_menu();
void player_menu_timer_ih();

#endif
