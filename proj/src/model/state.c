#include "state.h"

extern uint8_t scancode;
extern uint8_t byte_index;
extern vbe_mode_info_t mode_info;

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

void update_mouse_state() {
    // todo
    (mouse_ih)();
    return;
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
    
    return '\0';
}
