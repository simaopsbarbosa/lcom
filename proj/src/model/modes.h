#ifndef _MODES_H_
#define _MODES_H_
#include <lcom/lcf.h>
#include "view/view.h"
#include "model/state.h"
#include "model/player_menu.h"
#include "model/game_menu.h"
#include "model/game_over_menu.h"

typedef void (*HandlerFn)(void);

extern HandlerFn  mouse_ih_array[5];
extern HandlerFn  keyboard_ih_array[5];
extern HandlerFn  timer_ih_array[5];

typedef enum {
    ONE_PLAYER,
    TWO_PLAYERS,
} PlayerMode;

typedef enum {
    P1,
    P2,
    NO_ONE,
} Winner;

typedef struct {
    int player1;
    int player2;
} TimeDiff;

typedef enum {
    PLAYER_MENU,
    GAMEMODE_MENU,
    GUESS_MODE,
    REACT_MODE,
    GAME_OVER
} GameMode;

void change_mode(GameMode new_mode);

#endif
