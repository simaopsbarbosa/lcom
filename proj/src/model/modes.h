#ifndef _MODES_H_
#define _MODES_H_
#include <lcom/lcf.h>
#include "view/view.h"
#include "model/state.h"
#include "model/player_menu.h"
#include "model/gamemode_menu.h"
#include "model/react_mode.h"
#include "model/guess_mode.h"
#include "model/game_over_menu.h"
#include "model/instructions.h"
#include "view/player_menu_view.h"
#include "view/gamemode_menu_view.h"
#include "view/react_mode_view.h"
#include "view/guess_mode_view.h"
#include "view/game_over_view.h"
#include "view/instructions_view.h"

typedef void (*HandlerFn)(void);

extern HandlerFn mouse_ih_array[6];
extern HandlerFn keyboard_ih_array[6];
extern HandlerFn timer_ih_array[6];

extern HandlerFn mode_init[6];

typedef enum {
    ONE_PLAYER,
    TWO_PLAYERS,
} PlayerMode;

typedef enum {
    SOMEONE,
    NO_ONE,
} Winner;

typedef struct {
    int player1;
    int player2;
} TimeDiff;

typedef enum {
    PLAYER_MENU,
    GAMEMODE_MENU,
    REACT_MODE,
    GUESS_MODE,
    INSTRUCTIONS_SCREEN,
    GAME_OVER,
    NO
} GameMode;

void change_mode(GameMode new_mode);

#endif
