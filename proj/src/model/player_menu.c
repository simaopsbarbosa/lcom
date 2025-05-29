#include "player_menu.h"

extern uint8_t scancode;

extern GameMode gameMode;
extern GameMode previousGameMode;
extern GameState gameState;
extern PlayerMode playerMode;

int player_menu_selected_option;
int num_players;

void player_menu_init() {
    num_players = 1;
    player_menu_selected_option = 0;
    draw_player_menu_frame();
}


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
                    break;
                case 1: // 2 players mode
                    playerMode = TWO_PLAYERS;
                    change_mode(GAMEMODE_MENU);
                    break;
                case 2: // instructions
                    change_mode(INSTRUCTIONS_SCREEN);
                    break;
                case 3: // exit game
                    gameState = EXIT;
                    break;
            }
            break;
    }
}

void player_menu_timer_ih() {
    if (gameMode != PLAYER_MENU) return;
    draw_player_menu_frame();
}
