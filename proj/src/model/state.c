#include "state.h"
#include "../controllers/KBC/mouse.h"

#define MOUSE_SENSITIVITY 1

extern uint8_t scancode;
extern uint8_t byte_index;
extern vbe_mode_info_t mode_info;
extern struct packet pp;
extern uint8_t current_mouse_byte_index;
extern int cursor_x, cursor_y;
extern int constrained_mouse_x, constrained_mouse_y;
char last_mouse_button[32] = "";

GameState gameState = RUNNING;

int timer_interrupts = 0;

char last_key_pressed[16];

void update_timer_state() {
    swap_buffers();
    timer_interrupts++;
}

void update_keyboard_state() {
    (kbc_ih)();
    char c = 0;
    switch (scancode) {
        case ESC_KEY:
            gameState = EXIT;
            break;
        default:
            c = scancode_to_char(scancode);
            if (c) {
                sprintf(last_key_pressed, "Key: %c", c);
            }
            break;
    }
    draw_new_frame();
}


char scancode_to_char(uint8_t scancode){
    if (scancode == 0x1E) return 'A';
    if (scancode == 0x30) return 'B';
    if (scancode == 0x2E) return 'C';
    if (scancode == 0x20) return 'D';
    if (scancode == 0x12) return 'E';
    if (scancode == 0x21) return 'F';
    if (scancode == 0x22) return 'G';
    if (scancode == 0x23) return 'H';
    if (scancode == 0x17) return 'I';
    if (scancode == 0x24) return 'J';
    if (scancode == 0x25) return 'K';
    if (scancode == 0x26) return 'L';
    if (scancode == 0x32) return 'M';
    if (scancode == 0x31) return 'N';
    if (scancode == 0x18) return 'O';
    if (scancode == 0x19) return 'P';
    if (scancode == 0x10) return 'Q';
    if (scancode == 0x13) return 'R';
    if (scancode == 0x1F) return 'S';
    if (scancode == 0x14) return 'T';
    if (scancode == 0x16) return 'U';
    if (scancode == 0x2F) return 'V';
    if (scancode == 0x11) return 'W';
    if (scancode == 0x2D) return 'X';
    if (scancode == 0x15) return 'Y';
    if (scancode == 0x2C) return 'Z';
    if (scancode == 0x02) return '1';
    if (scancode == 0x03) return '2'; 
    if (scancode == 0x04) return '3'; 
    if (scancode == 0x05) return '4'; 
    if (scancode == 0x06) return '5'; 
    if (scancode == 0x07) return '6'; 
    if (scancode == 0x08) return '7'; 
    if (scancode == 0x09) return '8'; 
    if (scancode == 0x0A) return '9'; 
    if (scancode == 0x0B) return '0';  
    
    return '\0';
}

void update_mouse_state() {
    mouse_ih();
    mouse_sync();

    if (current_mouse_byte_index == 3) {
        generate_packet();
        current_mouse_byte_index = 0;        
        int16_t scaled_dx = (int16_t) (pp.delta_x * MOUSE_SENSITIVITY);
        int16_t scaled_dy = (int16_t) (pp.delta_y * MOUSE_SENSITIVITY);

        cursor_x += scaled_dx;
        cursor_y -= scaled_dy;

        if (cursor_x < 0) cursor_x = 0;
        if (cursor_y < 0) cursor_y = 0;
        if (cursor_x + 16 >= mode_info.XResolution) cursor_x = mode_info.XResolution - 16;
        if (cursor_y + 16 >= mode_info.YResolution) cursor_y = mode_info.YResolution - 16;

        if (isLeftButtonPressed())
            sprintf(last_mouse_button, "Mouse: Left button pressed");
        else if (isRightButtonPressed())
            sprintf(last_mouse_button, "Mouse: Right button pressed");
        else
            last_mouse_button[0] = '\0';
    }

    draw_new_frame();
}
