#include "model/modes.h"

GameMode gameMode = PLAYER_MENU;

HandlerFn mouse_ih_array[5] = {update_mouse_state_menu, NULL, NULL, NULL, NULL};
HandlerFn keyboard_ih_array[5] = {NULL, NULL, NULL, NULL, NULL};
HandlerFn  display_ih_array[5] = {draw_menu_frame, NULL, NULL, NULL, NULL};
