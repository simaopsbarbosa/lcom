#ifndef _UTILS_H_
#define _UTILS_H_

//fill the nulls with the respective ih functions for each mode.
void* mouse_ih_array[5] = {NULL, NULL, NULL, NULL, NULL};
void* keyboard_ih_array[5] = {NULL, NULL, NULL, NULL, NULL};
void* display_ih_array[5] = {NULL, NULL, NULL, NULL, NULL};

#define PLAYER_MENU 0
#define GAMEMODE_MENU 1
#define GUESS_MODE 2
#define REACT_MODE 3
#define GAME_OVER 4

#endif