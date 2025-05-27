#include "react_mode.h"

// GAME externs
extern GameMode gameMode;
extern GameMode previousGameMode;
extern Winner winner;
extern PlayerMode playerMode;
extern TimeDiff timeDiff;

// VIDEO externs
extern uint8_t *drawing_frame_buffer;
extern vbe_mode_info_t mode_info;

// KEYBOARD externs
extern char last_key_pressed[16];


int elapsed_int;
int target_int;
int max_int = 13 * 60; // 13 seconds

bool p1_pressed;
bool p2_pressed;

int random_number(int min, int max) {
    return min + rand() % (max - min + 1);
}


void (draw_react_mode)(void) { //Draw NOT finished

    if(elapsed_int < target_int) {
        video_draw_rectangle(0, 0, mode_info.XResolution, mode_info.YResolution, 0xFF0000, drawing_frame_buffer);
    }else {
        video_draw_rectangle(0, 0, mode_info.XResolution, mode_info.YResolution, 0x00FF00, drawing_frame_buffer);
    }

    video_draw_text(10, 10, 0xFFFFFF, "Reaction Test", drawing_frame_buffer, 3);
    video_draw_text(10, 50, 0xFFFFFF, "Press psace to stop", drawing_frame_buffer, 3);
}

void (react_mode_timer_ih)(void) {
    if(gameMode != REACT_MODE) return;
    if (previousGameMode != REACT_MODE) {
        p1_pressed = false;
        p2_pressed = false;
        elapsed_int = 0;
        target_int = random_number(3*60, 10*60); // Random timer interrupt between 3 and 10 seconds
        previousGameMode = REACT_MODE;
        draw_react_mode();
        return;
    }

    if (p1_pressed && p2_pressed) {
        change_mode(GAME_OVER);
    } else {
        elapsed_int += 1;
    }

    if( elapsed_int == target_int) {draw_react_mode();}
}

void (react_mode_keyboard_ih)(void) {
    if(gameMode != REACT_MODE) return;

    if (last_key_pressed[0] == ' ' && !p1_pressed) {
        p1_pressed = true;
        timeDiff.player1 = (int)((elapsed_int - target_int) * 1000 / 60.0); // in milliseconds
        if(playerMode == ONE_PLAYER) {change_mode(GAME_OVER);}
    }
}

void (react_mode_mouse_ih)(void) { // Not implemented yet (Need full mouse buttons implementation)
   if(gameMode != REACT_MODE) return;
   if(playerMode == ONE_PLAYER) return;

   if()

}