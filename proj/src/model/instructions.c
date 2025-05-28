#include "instructions.h"

extern uint8_t scancode;
extern GameMode previousGameMode;

void keyboard_instructions() {
    switch (scancode) {
        case ENTER_KEY:  // go back
            change_mode(previousGameMode);
            break;
    }
    draw_instructions_frame();
}

