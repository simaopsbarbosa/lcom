#include "react_mode_view.h"
#include <lcom/lcf.h>

void draw_react_mode_frame(int elapsed_seconds, int target_seconds) { //Draw NOT finished

    if(elapsed_seconds < target_seconds) {
        video_draw_rectangle(0, 0, mode_info.XResolution, mode_info.YResolution, 0xFF0000, drawing_frame_buffer);
    }else {
        video_draw_rectangle(0, 0, mode_info.XResolution, mode_info.YResolution, 0x00FF00, drawing_frame_buffer);
    }

    video_draw_text(10, 10, 0xFFFFFF, "Reaction Test", drawing_frame_buffer, 3);
    video_draw_text(10, 70, 0xFFFFFF, "Press SPACE when the screen", drawing_frame_buffer, 3);
    video_draw_text(10, 110, 0xFFFFFF, "turns green", drawing_frame_buffer, 3);
    
}
