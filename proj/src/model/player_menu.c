#include "player_menu.h"

extern uint8_t scancode;

extern GameMode gameMode;
extern int gameState;

int selected_option = 0;

// extern uint8_t byte_index;
// extern vbe_mode_info_t mode_info;
// extern struct packet pp;
// extern uint8_t current_mouse_byte_index;
// extern int cursor_x, cursor_y;
// char last_mouse_button[32] = "";

void mouse_player_menu() {
    // if (current_mouse_byte_index == 3) {
    //     generate_packet();
    //     current_mouse_byte_index = 0;        
    //     int16_t scaled_dx = (int16_t) (pp.delta_x * MOUSE_SENSITIVITY);
    //     int16_t scaled_dy = (int16_t) (pp.delta_y * MOUSE_SENSITIVITY);
        
    //     if (!isLeftButtonPressed() && !isRightButtonPressed()) last_mouse_button[0] = '\0';
        
    //     if (scaled_dx == 0 && scaled_dy == 0) {
    //         return;
    //     }

    //     cursor_x += scaled_dx;
    //     cursor_y -= scaled_dy;
        
    //     if (cursor_x < 0) cursor_x = 0;
    //     if (cursor_y < 0) cursor_y = 0;
    //     if (cursor_x + 16 >= mode_info.XResolution) cursor_x = mode_info.XResolution - 16;
    //     if (cursor_y + 16 >= mode_info.YResolution) cursor_y = mode_info.YResolution - 16;
        
    //     draw_menu_frame();
    // }
}

void keyboard_player_menu() {
    switch (scancode) {
        case UP_ARROW:
            if (selected_option > 0) selected_option--;
            break;
        case DOWN_ARROW:
            if (selected_option < 3) selected_option++;
            break;
        case ENTER_KEY: 
            switch (selected_option) {
                case 0: // guess mode
                    gameMode = GUESS_MODE;
                    break;
                case 1: // react mode
                    gameMode = REACT_MODE;
                    break;
                case 2: // instructions
                    gameMode = GAMEMODE_MENU;
                    break;
                case 3: // exit game
                    gameState = EXIT;
                    break;
            }
            break;
    }
    draw_player_menu_frame();
}
