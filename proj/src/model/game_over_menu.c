#include "game_over_menu.h"

extern uint8_t scancode;
extern GameMode gameMode;
extern GameState gameState;
extern GameMode previousGameMode;

extern PlayerMode playerMode;
extern Winner winner;
extern TimeDiff timeDiff;

int game_over_menu_selected_option;

void game_over_init() {
    game_over_menu_selected_option = 0;
    draw_game_over_frame();
}

void keyboard_game_over_menu() {
    switch (scancode) {
        case UP_ARROW:
            if (game_over_menu_selected_option > 0) game_over_menu_selected_option--;
            break;
        case DOWN_ARROW:
            if (game_over_menu_selected_option < 1) game_over_menu_selected_option++;
            break;
        case ENTER_KEY: 
            switch (game_over_menu_selected_option) {
                case 0: // play again
                    change_mode(previousGameMode);
                    break;
                case 1: // go back
                    change_mode(GAMEMODE_MENU);
                    break;
            }
            break;
    }
}

void game_over_timer_ih() {
    if (gameMode != GAME_OVER) return;
    draw_game_over_frame();
}
