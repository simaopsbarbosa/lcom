#include <lcom/lcf.h>
#include <stdbool.h>
#include <stdio.h>
#include "../utils/modes.h"

static int seconds_elapsed = 0;
static bool key_pressed = false;

void guess_mode_init() {
  seconds_elapsed = 0;
  key_pressed = false;
  printf("[GUESS MODE] Mode started. Waiting for key press...\n");
}

void guess_mode_handler() {
  if (!key_pressed) {
    seconds_elapsed++;
    printf("[GUESS MODE] Seconds elapsed: %d\n", seconds_elapsed);
  }
}

void guess_mode_keyboard_handler() {
  if (!key_pressed) {
    key_pressed = true;
    printf("[GUESS MODE] Key pressed after %d seconds.\n", seconds_elapsed);
  }
}
