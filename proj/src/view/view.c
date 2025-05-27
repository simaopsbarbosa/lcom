#include "view.h"

uint8_t *main_frame_buffer;
uint8_t *secondary_frame_buffer;
uint8_t *drawing_frame_buffer;
uint32_t frame_buffer_size;

extern int timer_interrupts;
extern vbe_mode_info_t mode_info;
extern char last_key_pressed[16];
extern int countdown;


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

void draw_new_frame() {
    video_draw_rectangle(0, 0, mode_info.XResolution, mode_info.YResolution, 0x0000FF, drawing_frame_buffer);
    video_draw_xpm((xpm_row_t *)plane, 50, 40, drawing_frame_buffer);
    video_draw_text(10, 10, 0xFFFFFF, last_key_pressed, drawing_frame_buffer, 2);

    char timer_str[16];
    snprintf(timer_str, sizeof(timer_str), "Time: %d", timer_interrupts / 60);
    video_draw_text(10, 30, 0xFFFFFF, timer_str, drawing_frame_buffer, 2);

    char countdown_str[16];
    snprintf(countdown_str, sizeof(countdown_str), "Countdown: %d", countdown);
    video_draw_text(10, 48, 0xFFFFFF, countdown_str, drawing_frame_buffer, 2);
}
