#include "../modes/guess_mode.h"
#include "modes.h"
#include <stddef.h> 

void (*mouse_ih_array[5])() = {
  NULL, NULL, NULL, NULL, NULL
};

void (*keyboard_ih_array[5])() = {
  NULL, NULL, guess_mode_keyboard_handler, NULL, NULL
};

void (*draw_ih_array[5])() = {
  NULL, NULL, guess_mode_handler, NULL, NULL
};
