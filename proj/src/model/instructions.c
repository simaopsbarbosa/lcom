#include "instructions.h"

extern uint8_t scancode;
extern GameMode previousMode;

void keyboard_instructions() {
    switch (scancode) {
        case ENTER_KEY:  // go back
            change_mode(previousMode);
            break;
    }
    draw_instructions_frame();
}

