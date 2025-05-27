#include "controllers/KBC/keyboard.h"
#include "controllers/KBC/mouse.h"
#include "controllers/video/video.h"
#include "view/view.h"
#include "model/state.h"
#include "model/modes.h"

#ifndef _LCOM_PLAYER_MENU_H_
#define _LCOM_PLAYER_MENU_H_

extern int selected_option;

void mouse_player_menu();
void keyboard_player_menu();

#endif
