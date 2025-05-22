#ifndef _UTILS_H_
#define _UTILS_H_

#define PLAYER_MENU 0
#define GAMEMODE_MENU 1
#define GUESS_MODE 2
#define REACT_MODE 3
#define GAME_OVER 4

void guess_mode_init();
void guess_mode_handler();
void guess_mode_keyboard_handler();

extern void (*mouse_ih_array[5])();
extern void (*keyboard_ih_array[5])();
extern void (*draw_ih_array[5])();

#endif
