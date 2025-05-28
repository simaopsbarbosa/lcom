#include "model/modes.h"

GameMode gameMode = PLAYER_MENU;
GameMode previousGameMode = PLAYER_MENU;
Winner winner = SOMEONE;
PlayerMode playerMode = ONE_PLAYER;
TimeDiff timeDiff = {0, 0};

HandlerFn mouse_ih_array[6] = {NULL, NULL, react_mode_mouse_ih, guess_mode_mouse_ih, NULL, NULL};
HandlerFn keyboard_ih_array[6] = {keyboard_player_menu, keyboard_game_menu, react_mode_keyboard_ih, guess_mode_keyboard_ih, keyboard_instructions, keyboard_game_over_menu};
HandlerFn timer_ih_array[6] = {NULL, NULL, react_mode_timer_ih, guess_mode_timer_ih, NULL, NULL};

void change_mode(GameMode new_mode) {
    if (new_mode == gameMode) return;

    previousGameMode = gameMode;
    gameMode = new_mode;
    return;
}

