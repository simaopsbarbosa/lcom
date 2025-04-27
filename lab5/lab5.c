#include <lcom/lcf.h>

#include <lcom/lab5.h>

#include <stdint.h>
#include <stdio.h>

// Any header files included below this line should have been created by you

#include "keyboard.h"
#include "timer.c"
#include "video.h"

extern vbe_mode_info_t mode_info;
extern uint8_t scancode;

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/lab5/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab5/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int(video_test_init)(uint16_t mode, uint8_t delay) {
  if (enable_graphic_mode(mode) != 0) {
    printf("[ERROR] enable_graphic_mode() failed\n");
    return 1;
  }

  sleep(delay);

  if (vg_exit() != 0) {
    printf("[ERROR] vg_exit() failed\n");
    return 1;
  }
  return 0;
}

int(video_test_rectangle)(uint16_t mode, uint16_t x, uint16_t y, uint16_t width, uint16_t height,
                          uint32_t color) {

  if (get_frame_buffer(mode) != 0) {
    return 1;
  }
  if (enable_graphic_mode(mode) != 0) {
    return 1;
  }

  uint32_t normalized_color = get_normalized_color(color);
  if (vg_draw_rectangle(x, y, width, height, normalized_color) != 0) {
    return 1;
  }

  int ipc_status;
  message msg;
  uint8_t mask_keyboard;

  if (keyboard_subscribe_interrupts(&mask_keyboard) != 0) {
    return 1;
  }

  while (scancode != ESC_KEY) {
    if (driver_receive(ANY, &msg, &ipc_status) != 0) {
      printf("[ERROR] driver_receive() failed \n");
      continue;
    }
    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
      case HARDWARE:
        if (msg.m_notify.interrupts & mask_keyboard)
          kbc_ih();
        break;
      default:
        break;
      }
    }
  }

  if (keyboard_unsubscribe_interrupts() != 0) {
    return 1;
  }

  if (vg_exit() != 0) {
    return 1;
  }

  return 0;
}

int(video_test_pattern)(uint16_t mode, uint8_t no_rectangles, uint32_t first, uint8_t step) {
  if (get_frame_buffer(mode) != 0) {
    return 1;
  }
  if (enable_graphic_mode(mode) != 0) {
    return 1;
  }

  

  int ipc_status;
  message msg;
  uint8_t mask_keyboard;

  if (keyboard_subscribe_interrupts(&mask_keyboard) != 0) {
    return 1;
  }

  while (scancode != ESC_KEY) {
    if (driver_receive(ANY, &msg, &ipc_status) != 0) {
      printf("[ERROR] driver_receive() failed \n");
      continue;
    }
    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
      case HARDWARE:
        if (msg.m_notify.interrupts & mask_keyboard)
          kbc_ih();
        break;
      default:
        break;
      }
    }
  }

  if (keyboard_unsubscribe_interrupts() != 0) {
    return 1;
  }

  if (vg_exit() != 0) {
    return 1;
  }

  return 0;
}

int(video_test_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {
  /* To be completed */
  printf("%s(%8p, %u, %u): under construction\n", __func__, xpm, x, y);

  return 1;
}

int(video_test_move)(xpm_map_t xpm, uint16_t xi, uint16_t yi, uint16_t xf, uint16_t yf,
                     int16_t speed, uint8_t fr_rate) {
  /* To be completed */
  printf("%s(%8p, %u, %u, %u, %u, %d, %u): under construction\n", __func__, xpm, xi, yi, xf, yf,
         speed, fr_rate);

  return 1;
}
