#include "instructions_view.h"

extern bool instructions_button_hovered;

extern struct Sprite background;
extern struct Sprite logo;
extern struct Sprite button;
extern struct Sprite button_hovered;
extern struct Sprite cursor;

void draw_instructions_frame() {
    video_draw_xpm(background, 0, 0, drawing_frame_buffer);

    video_draw_text((mode_info.XResolution - (strlen("INSTRUCTIONS") * 8 * 4)) / 2, 10, 0xFFFFFF, "INSTRUCTIONS", drawing_frame_buffer, 4);
    video_draw_text(10, 70, 0xFF0000, "GUESS MODE: ", drawing_frame_buffer, 3);
    video_draw_text(10, 100, 0xFFFFFF, "Guess when an amount of seconds have passed", drawing_frame_buffer, 2);
    video_draw_text(10, 130, 0xFFFFFF, "Game starts when screen turns green", drawing_frame_buffer, 2);
    video_draw_text(10, 160, 0xFFFFFF, "Press SPACE to stop the timer", drawing_frame_buffer, 2);


    video_draw_text(10, 250, 0x00FF00, "REACT MODE: ", drawing_frame_buffer, 3);
    video_draw_text(10, 280, 0xFFFFFF, "React as fast as you can!", drawing_frame_buffer, 2);
    video_draw_text(10, 310, 0xFFFFFF, "Press SPACE when the screen turns green", drawing_frame_buffer, 2);

    if (instructions_button_hovered) {
        video_draw_xpm(button_hovered, 268, 500, drawing_frame_buffer);
    } else {
        video_draw_xpm(button, 268, 500, drawing_frame_buffer);
    }
    video_draw_text((mode_info.XResolution - (strlen("GO BACK") * 8 * 2)) / 2, 520, 0x292929, "GO BACK", drawing_frame_buffer, 2);

    video_draw_xpm(cursor, cursor_x, cursor_y, drawing_frame_buffer);
}
