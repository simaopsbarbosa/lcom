#include "state.h"

extern uint8_t scancode;
extern uint8_t byte_index;
extern vbe_mode_info_t mode_info;

GameState gameState = RUNNING;
MenuState menuState = START;

int timer_interrupts = 0;

void update_timer_state() {
    swap_buffers();
    timer_interrupts++;
}

void update_keyboard_state() {
    (kbc_ih)();
    switch (scancode) {
        case ESC_KEY:
            gameState = EXIT;
            printf("ESC key pressed\n");
            break;
        default:
            break;
    }
    draw_new_frame();
}

void update_mouse_state() {
    // todo
    return;
}
