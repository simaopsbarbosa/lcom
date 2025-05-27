#include "state.h"
#include "../controllers/KBC/mouse.h"

#define MOUSE_SENSITIVITY 4

extern uint8_t scancode;
extern uint8_t byte_index;
extern vbe_mode_info_t mode_info;
extern struct packet pp;
extern uint8_t current_mouse_byte_index;
extern int cursor_x, cursor_y;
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
            break;
    }
}

void update_mouse_state() {
    mouse_ih();
    mouse_sync();
}

