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
extern uint32_t counter;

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

int wait_for_ESC_KEY() {
  int ipc_status;
  message msg;
  uint8_t mask_keyboard;

  if (keyboard_subscribe_interrupts(&mask_keyboard) != 0) {
    printf("[ERROR] can't subscribe to keyboard \n");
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
        if (msg.m_notify.interrupts & mask_keyboard) {
          kbc_ih();
        }
        break;
      default:
        break;
      }
    }
  }

  if (keyboard_unsubscribe_interrupts() != 0) {
    printf("[ERROR] can't unsubscribe to keyboard \n");
    return 1;
  }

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

  if (wait_for_ESC_KEY() != 0) {
    return 1;
  }

  if (vg_exit() != 0) {
    printf("[ERROR] vg_exit() failed\n");
    return 1;
  }

  return 0;
}

int (video_test_pattern)(uint16_t mode, uint8_t no_rectangles, uint32_t first, uint8_t step) {
  if (get_frame_buffer(mode) != 0) {
    return 1;
  }
  if (enable_graphic_mode(mode) != 0) {
    return 1;
  }

  if (no_rectangles == 0) {
    printf("[ERROR] no_rectangles cannot be 0 \n");
    return 1;
  }

  int width = mode_info.XResolution / no_rectangles;
  int height = mode_info.YResolution / no_rectangles;

  for (uint32_t i = 0; i < no_rectangles; i++) {
    for (uint32_t j = 0; j < no_rectangles; j++) {
      uint32_t color;

      if (mode_info.MemoryModel == INDEXED_COLOR) {
        // indexed mode
        color = (first + (i * no_rectangles + j) * step) % (1 << mode_info.BitsPerPixel);
      } else {
        // direct mode
        uint32_t R = (get_red_component(first) + j * step) % (1 << mode_info.RedMaskSize);
        uint32_t G = (get_green_component(first) + i * step) % (1 << mode_info.GreenMaskSize);
        uint32_t B = (get_blue_component(first) + (i + j) * step) % (1 << mode_info.BlueMaskSize);

        color = (R << mode_info.RedFieldPosition) | (G << mode_info.GreenFieldPosition) | (B << mode_info.BlueFieldPosition);
      }

      if (vg_draw_rectangle(j * width, i * height, width, height, color)) {
        return 1;
      }
    }
  }

  if (wait_for_ESC_KEY() != 0) {
    return 1;
  }

  if (vg_exit() != 0) {
    printf("[ERROR] vg_exit() failed\n");
    return 1;
  }

  return 0;
}

int(video_test_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {

  if (get_frame_buffer(0x105) != 0) {
    return 1;
  }

  if (enable_graphic_mode(0x105) != 0) {
    return 1;
  }


  if (vg_draw_xpm(xpm, x, y) != 0) {
    printf("[ERROR] vg_draw_xpm() failed \n");
    return 1;
  }

  if (wait_for_ESC_KEY() != 0) {
    return 1;
  }

  if (vg_exit() != 0) {
    printf("[ERROR] vg_exit() failed \n");
    return 1;
  }

  return 0;
}

int(video_test_move)(xpm_map_t xpm, uint16_t xi, uint16_t yi, uint16_t xf, uint16_t yf,
                     int16_t speed, uint8_t fr_rate) {

  if (xi < 0 || yi < 0 || xf < 0 || yf < 0) {
    printf("[ERROR] xi, yi, xf, yf cannot be negative \n");
    return 1;
  }

  if (xi > 1023 || yi > 767 || xf > 1023 || yf > 767) {
    printf("[ERROR] xi, yi, xf, yf cannot be greater than screen resolution \n");
    return 1;
  }

  if (speed == 0) {
    printf("[ERROR] speed cannot be 0 \n");
    return 1;
  }

  if (fr_rate == 0 || 60 % fr_rate != 0) {
    printf("[ERROR] fr_rate must be a divisor of 60 \n");
    return 1;
  }

  int ipc_status;
  message msg;
  uint8_t mask_keyboard = 0;
  uint8_t mask_timer = 0;

  if (keyboard_subscribe_interrupts(&mask_keyboard) != 0) {
    printf("[ERROR] can't subscribe to keyboard \n");
    return 1;
  }

  if (timer_subscribe_int(&mask_timer) != 0) {
    return 1;
  }

  if (timer_set_frequency(0, fr_rate) != 0) {
    printf("[ERROR] timer_set_frequency() failed\n");
    return 1;
  }

  uint16_t x = xi;
  uint16_t y = yi;
  bool isHorizontal = yi == yf;
  int frame_counter = 0; 
  int frames_per_update = 60 / fr_rate; 

  if (get_frame_buffer(0x105) != 0) {
    return 1;
  }

  if (enable_graphic_mode(0x105) != 0) {
    return 1;
  }

  if (vg_draw_xpm(xpm, xi, yi) != 0) {
    printf("[ERROR] vg_draw_xpm() failed while drawing initial position \n");
    return 1;
  }

  bool done = false;
  while (scancode != ESC_KEY) {

    if (driver_receive(ANY, &msg, &ipc_status) != 0) {
      printf("[ERROR] driver_receive() failed \n");
      continue;
    }

    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
      case HARDWARE:

        if (msg.m_notify.interrupts & mask_keyboard) {
          kbc_ih();
        }

        if (msg.m_notify.interrupts & mask_timer) {
          frame_counter++;

          if (frame_counter >= frames_per_update) {
            frame_counter = 0;

            if (vg_draw_rectangle(x, y, 100, 100, 0) != 0) {
              printf("[ERROR] vg_draw_rectangle() failed \n");
              return 1;
            }

            if (speed > 0) {
              if (isHorizontal) {
                x = x + speed;
                if (x > xf) {
                  x = xf;
                }
              } else {
                y = y + speed;
                if (y > yf) { 
                  y = yf;
                }
              }
            } 

            if (speed < 0) {
              if (isHorizontal) {
                x = x + 1;
                if (x > xf) {
                  x = xf;
                }
              } else {
                y = x + 1;
                if (y > yf) {
                  y = yf;
                }
              }
            }

            if (vg_draw_xpm(xpm, x, y) != 0) {
              printf("[ERROR] vg_draw_xpm() failed \n");
              return 1;
            }
            done = (x == xf && y == yf);
          }
        }
      }
    }
  }

  if (vg_exit() != 0) {
    printf("[ERROR] vg_exit() failed \n");
    return 1;
  }

  if (timer_unsubscribe_int() != 0) {
    printf("[ERROR] can't unsubscribe to timer \n");
    return 1;
  }

  if (keyboard_unsubscribe_interrupts() != 0) {
    printf("[ERROR] can't unsubscribe to keyboard \n");
    return 1;
  }

  return 0;
}
