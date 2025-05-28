#include <lcom/lcf.h>
#include "view.h"

uint8_t *main_frame_buffer;
uint8_t *secondary_frame_buffer;
uint8_t *drawing_frame_buffer;
uint32_t frame_buffer_size;

extern int timer_interrupts;
extern vbe_mode_info_t mode_info;
extern char last_key_pressed[16];
extern int cursor_x, cursor_y;
extern char last_mouse_button[32];

int set_frame_buffers(uint16_t mode) {
    if (get_frame_buffer(mode, &main_frame_buffer)) return 1;
    frame_buffer_size = mode_info.XResolution * mode_info.YResolution * ((mode_info.BitsPerPixel + 7) / 8);
    
    secondary_frame_buffer = (uint8_t *) malloc(frame_buffer_size);
    drawing_frame_buffer = secondary_frame_buffer;
    
    return 0;
}

void swap_buffers() {
    memcpy(main_frame_buffer, secondary_frame_buffer, frame_buffer_size);
}


// -------- draw menus --------

extern int player_menu_selected_option;

void draw_player_menu_frame() {
    video_draw_xpm((xpm_row_t *)background, 0, 0, drawing_frame_buffer);
    video_draw_xpm((xpm_row_t *)logo, 194, 46, drawing_frame_buffer);

    for (int i = 0; i < 4; i++) {
        if (i == player_menu_selected_option) {
            video_draw_xpm((xpm_row_t *)button_hovered, 268, 284 + 62 * i, drawing_frame_buffer); // highlight selected option
        } else {
            video_draw_xpm((xpm_row_t *)button, 268, 284 + 62 * i, drawing_frame_buffer);  // normal option
        }
    }
    
    video_draw_centered_text(284 + 20 + 62 * 0, 0x292929, "1 PLAYER", drawing_frame_buffer, 2);
    video_draw_centered_text(284 + 20 + 62 * 1, 0x292929, "2 PLAYERS", drawing_frame_buffer, 2);
    video_draw_centered_text(284 + 20 + 62 * 2, 0x292929, "INSTRUCTIONS", drawing_frame_buffer, 2);
    video_draw_centered_text(284 + 20 + 62 * 3, 0x292929, "EXIT GAME", drawing_frame_buffer, 2);
}

extern int game_menu_selected_option;

void draw_game_menu_frame() {
    video_draw_xpm((xpm_row_t *)background, 0, 0, drawing_frame_buffer);
    video_draw_xpm((xpm_row_t *)logo, 194, 46, drawing_frame_buffer);

    for (int i = 0; i < 4; i++) {
        if (i == game_menu_selected_option) {
            video_draw_xpm((xpm_row_t *)button_hovered, 268, 284 + 62 * i, drawing_frame_buffer); // highlight selected option
        } else {
            video_draw_xpm((xpm_row_t *)button, 268, 284 + 62 * i, drawing_frame_buffer);  // normal option
        }
    }
    
    video_draw_centered_text(284 + 20 + 62 * 0, 0x292929, "GUESS MODE", drawing_frame_buffer, 2);
    video_draw_centered_text(284 + 20 + 62 * 1, 0x292929, "REACT MODE", drawing_frame_buffer, 2);
    video_draw_centered_text(284 + 20 + 62 * 2, 0x292929, "INSTRUCTIONS", drawing_frame_buffer, 2);
    video_draw_centered_text(284 + 20 + 62 * 3, 0x292929, "GO BACK", drawing_frame_buffer, 2);
}

extern int game_over_menu_selected_option;
extern GameMode gameMode;
extern GameMode previousGameMode;
extern Winner winner;
extern PlayerMode playerMode;
extern TimeDiff timeDiff;

void draw_game_over_menu_frame(){
    video_draw_xpm((xpm_row_t *)background, 0, 0, drawing_frame_buffer);
    video_draw_xpm((xpm_row_t *)logo, 194, 46, drawing_frame_buffer);

    if (playerMode == TWO_PLAYERS) {
        if (winner == NO_ONE) {
            video_draw_centered_text(233, 0xFF0000, "NO ONE WON", drawing_frame_buffer, 3);
            video_draw_centered_text(230, 0xFFFFFF, "NO ONE WON", drawing_frame_buffer, 3);
        } else if (winner == SOMEONE) {
            char message[64];
            if (abs(timeDiff.player1 / 60) == abs(timeDiff.player2 / 60)) {
                sprintf(message, "IT'S A TIE");
            } else {
                sprintf(message, "PLAYER %d WON", abs(timeDiff.player1) > abs(timeDiff.player2) ? 2 : 1);
            }
            video_draw_centered_text(233, 0xFF0000, message, drawing_frame_buffer, 3);
            video_draw_centered_text(230, 0xFFFFFF, message, drawing_frame_buffer, 3);

            char player1_time_diff[64];
            char player2_time_diff[64];
            sprintf(player1_time_diff, "PLAYER 1: %dms", timeDiff.player1 / 60);
            sprintf(player2_time_diff, "PLAYER 2: %dms", timeDiff.player2 / 60);
            video_draw_centered_text(320, 0xFFFFFF, player1_time_diff, drawing_frame_buffer, 2);
            video_draw_centered_text(340, 0xFFFFFF, player2_time_diff, drawing_frame_buffer, 2);

        }
    } else if (playerMode == ONE_PLAYER) {
        if (winner == NO_ONE) {
            video_draw_centered_text(233, 0xFF0000, "YOU LOST", drawing_frame_buffer, 3);
            video_draw_centered_text(230, 0xFFFFFF, "YOU LOST", drawing_frame_buffer, 3);
        } else if (winner == SOMEONE) {
            video_draw_centered_text(233, 0xFF0000, "RESULTS", drawing_frame_buffer, 3);
            video_draw_centered_text(230, 0xFFFFFF, "RESULTS", drawing_frame_buffer, 3);

            char player_time_diff[64];
            sprintf(player_time_diff, "REACTION TIME: %dms", timeDiff.player1 / 60);
            video_draw_centered_text(320, 0xFFFFFF, player_time_diff, drawing_frame_buffer, 2);
        }
    }
    
    for (int i = 0; i < 2; i++) {
        if (i == game_over_menu_selected_option) {
            video_draw_xpm((xpm_row_t *)button_hovered, 268, 284 + 62 * i + 62 * 2, drawing_frame_buffer); // highlight selected option
        } else {
            video_draw_xpm((xpm_row_t *)button, 268, 284 + 62 * i + 62 * 2, drawing_frame_buffer);  // normal option
        }
    }

    video_draw_centered_text(284 + 20 + 62 * 2, 0x292929, "PLAY AGAIN", drawing_frame_buffer, 2);
    video_draw_centered_text(284 + 20 + 62 * 3, 0x292929, "BACK TO MENU", drawing_frame_buffer, 2);
}

void draw_instructions_frame() {
    video_draw_xpm((xpm_row_t *)background, 0, 0, drawing_frame_buffer);

    video_draw_text((mode_info.XResolution - (strlen("INSTRUCTIONS") * 8 * 4)) / 2, 10, 0xFFFFFF, "INSTRUCTIONS", drawing_frame_buffer, 4);
    video_draw_text(10, 70, 0xFF0000, "GUESS MODE: ", drawing_frame_buffer, 3);
    video_draw_text(10, 100, 0xFFFFFF, "Guess when an amount of seconds have passed", drawing_frame_buffer, 2);
    video_draw_text(10, 130, 0xFFFFFF, "Game starts when screen turns green", drawing_frame_buffer, 2);
    video_draw_text(10, 160, 0xFFFFFF, "Press SPACE to stop the timer", drawing_frame_buffer, 2);


    video_draw_text(10, 250, 0x00FF00, "REACT MODE: ", drawing_frame_buffer, 3);
    video_draw_text(10, 280, 0xFFFFFF, "React as fast as you can!", drawing_frame_buffer, 2);
    video_draw_text(10, 310, 0xFFFFFF, "Press SPACE when the screen turns green", drawing_frame_buffer, 2);

    video_draw_xpm((xpm_row_t *)button_hovered, 268, 500, drawing_frame_buffer);
    video_draw_text((mode_info.XResolution - (strlen("GO BACK") * 8 * 2)) / 2, 520, 0x292929, "GO BACK", drawing_frame_buffer, 2);

}


// -------- draw game modes --------

void draw_react_mode_frame(int elapsed_int, int target_int) { //Draw NOT finished

    if(elapsed_int < target_int) {
        video_draw_rectangle(0, 0, mode_info.XResolution, mode_info.YResolution, 0xFF0000, drawing_frame_buffer);
    }else {
        video_draw_rectangle(0, 0, mode_info.XResolution, mode_info.YResolution, 0x00FF00, drawing_frame_buffer);
    }

    video_draw_text(10, 10, 0xFFFFFF, "Reaction Test", drawing_frame_buffer, 3);
    video_draw_text(10, 70, 0xFFFFFF, "Press SPACE when the screen", drawing_frame_buffer, 3);
    video_draw_text(10, 110, 0xFFFFFF, "turns green", drawing_frame_buffer, 3);
    
}

void draw_guess_mode_frame(int elapsed_int, int target_int) {
    if (elapsed_int < 3 * 60) {
        int seconds_passed = elapsed_int / 60;
        int seconds_left = 3 - seconds_passed;

        video_draw_rectangle(0, 0, mode_info.XResolution, mode_info.YResolution, 0xFF0000, drawing_frame_buffer);

        char message[64];
        sprintf(message, "Guess when %d seconds have passed", target_int / 60);  // target_int em segundos
        video_draw_text(10, 10, 0xFFFFFF, message, drawing_frame_buffer, 3);
        video_draw_text(10, 70, 0xFFFFFF, "Press SPACE to stop the timer", drawing_frame_buffer, 3);

        char buffer[16];
        sprintf(buffer, "%d", seconds_left);
        video_draw_text(150, 100, 0xFFFFFF, buffer, drawing_frame_buffer, 5);
    } else {
        video_draw_rectangle(0, 0, mode_info.XResolution, mode_info.YResolution, 0x00FF00, drawing_frame_buffer);
    }
}
