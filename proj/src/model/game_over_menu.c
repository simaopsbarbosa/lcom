#include "game_over_menu.h"
#include <lcom/lcf.h>

extern uint8_t scancode;
extern GameMode gameMode;
extern GameState gameState;
extern GameMode previousGameMode;


int game_over_menu_selected_option = 0;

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
                case 1: // exit game
                    gameState = EXIT;
                    break;
            }
            break;
    }
    draw_game_over_menu_frame();
}
