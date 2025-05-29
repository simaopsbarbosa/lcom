#include "gamemode_menu.h"

extern uint8_t scancode;

extern GameMode gameMode;
extern int gameState;
int game_menu_selected_option;

void gamemode_menu_init() {
    game_menu_selected_option = 0;
    draw_gamemode_menu_frame();
}

void keyboard_game_menu() {
    switch (scancode) {
        case UP_ARROW:
            if (game_menu_selected_option > 0) game_menu_selected_option--;
            break;
        case DOWN_ARROW:
            if (game_menu_selected_option < 3) game_menu_selected_option++;
            break;
        case ENTER_KEY: 
            switch (game_menu_selected_option) {
                case 0: // guess mode
                    change_mode(GUESS_MODE);
                    break;
                case 1: // react mode
                    change_mode(REACT_MODE);
                    break;
                case 2: // instructions
                    change_mode(INSTRUCTIONS_SCREEN);
                    break;
                case 3: // go back to player menu
                    gameMode = PLAYER_MENU;
                    break;
            }
            break;
    }
}

void gamemode_menu_timer_ih() {
    if (gameMode != GAMEMODE_MENU) return;
    draw_gamemode_menu_frame();
}
