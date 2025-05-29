#include "guess_mode_view.h"

void draw_guess_mode_frame(int elapsed_seconds, int target_seconds) {
    if (elapsed_seconds < 3) {
        video_draw_rectangle(0, 0, mode_info.XResolution, mode_info.YResolution, 0xFF0000, drawing_frame_buffer);

        char message[64];
        sprintf(message, "Guess when %d seconds have passed", target_seconds);  // target_int em segundos
        video_draw_text(10, 10, 0xFFFFFF, message, drawing_frame_buffer, 2);
        video_draw_text(10, 70, 0xFFFFFF, "Press SPACE to stop the timer", drawing_frame_buffer, 2);

        char buffer[16];
        sprintf(buffer, "%d", 3 - elapsed_seconds);
        video_draw_text(150, 100, 0xFFFFFF, buffer, drawing_frame_buffer, 5);
    } else {
        video_draw_rectangle(0, 0, mode_info.XResolution, mode_info.YResolution, 0x00FF00, drawing_frame_buffer);
    }
}
