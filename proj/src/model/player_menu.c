#include "player_menu.h"

extern uint8_t scancode;

extern GameMode gameMode;
extern GameState gameState;
extern PlayerMode playerMode;

int player_menu_selected_option = 0;
int num_players = 1; // default to 1 player mode

GameMode previousMode;

void keyboard_player_menu() {
    switch (scancode) {
        case UP_ARROW:
            if (player_menu_selected_option > 0) player_menu_selected_option--;
            break;
        case DOWN_ARROW:
            if (player_menu_selected_option < 3) player_menu_selected_option++;
            break;
        case ENTER_KEY: 
            switch (player_menu_selected_option) {
                case 0: // 1 player mode
                    playerMode = ONE_PLAYER;
                    change_mode(GAMEMODE_MENU);
                    draw_game_menu_frame(); // first frame of game menu
                    break;
                case 1: // 2 players mode
                    playerMode = TWO_PLAYERS;
                    change_mode(GAMEMODE_MENU);
                    draw_game_menu_frame(); // first frame of game menu
                    break;
                case 2: // instructions
                    previousMode = gameMode;
                    change_mode(INSTRUCTIONS_SCREEN);
                    draw_instructions_frame(); // first frame of instructions
                    break;
                case 3: // exit game
                    gameState = EXIT;
                    break;
            }
            break;
    }
    draw_player_menu_frame();
}
