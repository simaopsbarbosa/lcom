#include "view.h"
#include "../xpm/cursor_xpm.h"

uint8_t *main_frame_buffer;
uint8_t *secondary_frame_buffer;
uint8_t *drawing_frame_buffer;
uint32_t frame_buffer_size;

extern int timer_interrupts;
extern vbe_mode_info_t mode_info;
extern char last_key_pressed[16];
extern int constrained_mouse_x, constrained_mouse_y;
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

void draw_menu_frame() {
    video_draw_xpm((xpm_row_t *)background, 0, 0, drawing_frame_buffer);
    video_draw_xpm((xpm_row_t *)logo, 194, 46, drawing_frame_buffer);


    video_draw_xpm((xpm_row_t *)button, 268, 284, drawing_frame_buffer); // guess mode 
    video_draw_text(268 + 53, 284 + 20, 0x292929, "Guess Mode", drawing_frame_buffer, 2);

    video_draw_xpm((xpm_row_t *)button, 268, 346, drawing_frame_buffer); // react mode
    video_draw_text(268 + 53, 346 + 20, 0x292929, "React Mode", drawing_frame_buffer, 2);

    video_draw_xpm((xpm_row_t *)button, 268, 410, drawing_frame_buffer); // instructions
    video_draw_text(268 + 35, 410 + 20, 0x292929, "Instructions", drawing_frame_buffer, 2);

    video_draw_xpm((xpm_row_t *)button, 268, 472, drawing_frame_buffer); // exit game
    video_draw_text(268 + 62, 472 + 20, 0x292929, "Exit Game", drawing_frame_buffer, 2);

    video_draw_xpm((xpm_row_t *)cursor, cursor_x, cursor_y, drawing_frame_buffer);
}
