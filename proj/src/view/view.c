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
    
    video_draw_text(268 - (8 * 16 + 8 - 1), 284 + 20 + 62 * 0, 0x292929, "1 PLAYER", drawing_frame_buffer, 2);
    video_draw_text(268 - (9 * 16 + 9 - 1), 284 + 20 + 62 * 1, 0x292929, "2 PLAYERS", drawing_frame_buffer, 2);
    video_draw_text(268 - (12 * 16 + 12 - 1), 284 + 20 + 62 * 2, 0x292929, "INSTRUCTIONS", drawing_frame_buffer, 2);
    video_draw_text(268 - (9 * 16 + 9 - 1), 284 + 20 + 62 * 3, 0x292929, "EXIT GAME", drawing_frame_buffer, 2);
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
    
    video_draw_text(268 - (10 * 16 + 10 - 1), 284 + 20 + 62 * 0, 0x292929, "GUESS MODE", drawing_frame_buffer, 2);
    video_draw_text(268 - (10 * 16 + 10 - 1), 284 + 20 + 62 * 1, 0x292929, "REACT MODE", drawing_frame_buffer, 2);
    video_draw_text(268 - (12 * 16 + 12 - 1), 284 + 20 + 62 * 2, 0x292929, "INSTRUCTIONS", drawing_frame_buffer, 2);
    video_draw_text(268 - (7 * 16 + 7 - 1), 284 + 20 + 62 * 3, 0x292929, "GO BACK", drawing_frame_buffer, 2);
}
