#ifndef _LCOM_VIEW_H_
#define _LCOM_VIEW_H_

#include <minix/sysutil.h>
#include <lcom/lcf.h>

#include "controllers/video/video.h"
#include "model/state.h"
#include "model/modes.h"
#include "xpm/background.h"
#include "xpm/buttons.h"
#include "xpm/logo.h"
#include "xpm/cursor.h"

int set_frame_buffers(uint16_t mode);
void swap_buffers();

void draw_player_menu_frame();
void draw_game_menu_frame();
void draw_game_over_menu_frame();
void draw_instructions_frame();

void draw_react_mode_frame(int elapsed_int, int target_int);
void draw_guess_mode_frame(int elapsed_int, int target_int);

#endif
