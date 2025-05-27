#include "model/modes.h"

GameMode gameMode = PLAYER_MENU;

HandlerFn mouse_ih_array[5] = {NULL, NULL, NULL, NULL, NULL};
HandlerFn keyboard_ih_array[5] = {keyboard_player_menu, keyboard_game_menu, NULL, NULL, NULL};
HandlerFn  display_ih_array[5] = {NULL, NULL, NULL, NULL, NULL};
