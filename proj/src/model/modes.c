#include "model/modes.h"
#include "model/game_over_menu.h"

GameMode gameMode = PLAYER_MENU;
GameMode previousGameMode = PLAYER_MENU;
Winner winner = NO_ONE;
PlayerMode playerMode = ONE_PLAYER;
TimeDiff timeDiff = {0, 0};

HandlerFn mouse_ih_array[5] = {NULL, NULL, NULL, NULL, NULL};
HandlerFn keyboard_ih_array[5] = {keyboard_player_menu, keyboard_game_menu, NULL, NULL, keyboard_game_over_menu};
HandlerFn timer_ih_array[5] = {NULL, NULL, NULL, NULL, NULL};

void change_mode(GameMode new_mode) {
    if (new_mode == gameMode) return;

    previousGameMode = gameMode;
    gameMode = new_mode;
    return;
}

