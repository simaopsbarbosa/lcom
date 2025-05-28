#include "instructions.h"

extern uint8_t scancode;
extern GameMode previousMode;

void keyboard_instructions() {
    switch (scancode) {
        case ENTER_KEY:
            change_mode(previousMode);
            switch (previousMode) {
                case PLAYER_MENU:
                    draw_player_menu_frame();
                    break;
                case GAMEMODE_MENU:
                    draw_game_menu_frame();
                    break;
                default:
                    return;
            }
            return;
    }
    draw_instructions_frame();
}
