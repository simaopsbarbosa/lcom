// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <lcom/lab5.h>

#include <stdint.h>
#include <stdio.h>

#include "display.h"
#include "color.h"
#include "kbd.h"
#include "KBC.h"
#include "VBE.h"

extern int counter;
extern uint8_t scancode;
extern vbe_mode_info_t mode_info;

int fr_count = 0;

// Any header files included below this line should have been created by you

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

int (kbd_wait_esc)() { //Copied from lab3
  message msg;
  int ipc_status, r;
  uint8_t irq_set_kbd;

  if(kbd_subscribe_int(&irq_set_kbd) != 0) {
    printf("Error : Unable to subscribe");
    return 1;
  }

  while (scancode != ESC_BREAK_CODE) {
    if((r = driver_receive(ANY,&msg,&ipc_status)) != 0) {
      printf("Error : driver recieve failed with %d",r);
      return 1;
    }

    if(is_ipc_notify(ipc_status)){
      switch (_ENDPOINT_P(msg.m_source)) {
      case HARDWARE:
        if (msg.m_notify.interrupts & irq_set_kbd) {
          kbd_ih();
        }
      break;
      default:
      break;
      }
    }
  }

  if(kbd_unsubscribe_int() != 0) {
    printf("Error : Unable to unsubscribe.");
    return 1;
  }
  return 0;
}

int (video_test_init)(uint16_t mode, uint8_t delay) { //Using timer instead of system functions because studying for the test (did not work even though it is correct)
    // message msg;
    // int ipc_status, r;
    // uint8_t seconds = 0, irq_set_timer = 0;
    // uint16_t timer_freq = sys_hz(); 

    // if(timer_subscribe_int(&irq_set_timer) != 0){return 1;}

    // if(timer_set_frequency(0,timer_freq) != 0) return 1;
  
    if(set_graphic_mode(mode) != 0) return 1;

    /*
    while (seconds < delay) {
        if((r = driver_receive(ANY,&msg ,&ipc_status)) != 0){
            printf("Error : %d",r);
            return 1;
        } 
    
        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
            case HARDWARE:
                if(msg.m_notify.interrupts & irq_set_timer) {
                    timer_int_handler();
                    if(counter % timer_freq == 0 && counter != 0) { 
                      seconds++;
                      counter = 0;
                    }
                }
            break;
            default:
            break;
            }
        }
    }
    */
    sleep(delay);

    // if(set_text_mode() != 0) return 1;
    if(vg_exit() != 0) return 1;

    return 0;
}

int (video_test_rectangle)(uint16_t mode, uint16_t x, uint16_t y,
                          uint16_t width, uint16_t height, uint32_t color) {
  
  if(set_frame_buffer(mode)) return 1;

  if(set_graphic_mode(mode)) return 1;

  uint32_t new_color;
  if(parse_color(color, &new_color)) return 1;

  if(draw_rectangle(x, y, width, height, new_color)) return 1;

  if(kbd_wait_esc() != 0) return 1;

  // if(set_text_mode()) return 1;
  if(vg_exit() != 0) return 1;

  return 0;
}

int (video_test_pattern)(uint16_t mode, uint8_t no_rectangles, uint32_t first, uint8_t step) {
  if(set_frame_buffer(mode)) return 1;

  if(set_graphic_mode(mode)) return 1;

  int nrect_horizontal = mode_info.XResolution / no_rectangles;
  int nrect_vertical = mode_info.YResolution / no_rectangles;

  for (int i = 0 ; i < no_rectangles ; i++) {
    for (int j = 0 ; j < no_rectangles ; j++) {

      uint32_t color;

      if (mode_info.MemoryModel == DIRECT_COLOR) {
        color = direct_mode(i, j, step, first);
      } else {
        color = indexed_mode(i, j, step, first, no_rectangles);
      }

      if (draw_rectangle(j * nrect_horizontal, i * nrect_vertical, nrect_horizontal, nrect_vertical, color)) return 1;
    }
  }

  if(kbd_wait_esc() != 0) return 1;

  if(set_text_mode()) return 1;

  return 0;
}

int (video_test_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {

  if(set_frame_buffer(VBE_1024x768_INDEXED)) return 1;

  if(set_graphic_mode(VBE_1024x768_INDEXED)) return 1;

  if(print_xpm(xpm, x, y)) return 1;

  if(kbd_wait_esc() != 0) return 1;

  if(set_text_mode()) return 1;

  return 0;
}

int (move_position)(uint16_t* xi, uint16_t* yi, uint16_t xf, uint16_t yf, int16_t speed) {
  if (*xi>xf || *yi>yf){ return 1;}
  if(speed >= 0) {
    if (*xi < xf && *yi == yf) {
      *xi += speed;
      if (*xi > xf) *xi = xf;
    } else {
      *yi += speed;
      if (*yi > yf) *yi = yf;
    }
  }else {
    fr_count++;
    if(fr_count == -speed) {
      fr_count = 0;
      if (*xi < xf && *yi == yf) {
        *xi += 1;
      } else {
        *yi += 1;
      }
    }
  }
  return 0;
}

int (video_test_move)(xpm_map_t xpm, uint16_t xi, uint16_t yi, uint16_t xf, uint16_t yf,
                     int16_t speed, uint8_t fr_rate) {
  message msg;
  int ipc_status, r;
  uint8_t irq_set_timer = 0, irq_set_kbd = 0;

  if(set_frame_buffer(VBE_1024x768_INDEXED)) return 1;

  if(set_graphic_mode(VBE_1024x768_INDEXED)) return 1;
  
  if(timer_subscribe_int(&irq_set_timer) != 0) return 1;
  if(kbd_subscribe_int(&irq_set_kbd) != 0) return 1;

  if(timer_set_frequency(0, fr_rate) != 0) return 1;

  if(print_xpm(xpm, xi, yi)) return 1;

  while (scancode != ESC_BREAK_CODE && (xi < xf || yi < yf)) {
  
    if((r = driver_receive(ANY, &msg, &ipc_status)) != 0 ) {
      printf("Error");
      continue;
    }

    if(is_ipc_notify(ipc_status)) {
      switch(_ENDPOINT_P(msg.m_source)){
          case HARDWARE:

          if (msg.m_notify.interrupts & irq_set_kbd) {
              kbd_ih();
          }

          if (msg.m_notify.interrupts & irq_set_timer) {

            if (draw_rectangle(xi, yi, 100, 100, 0xFFFFFF) != 0) return 1;

            if(move_position(&xi, &yi, xf, yf, speed) != 0) return 1;
            
            if (print_xpm(xpm, xi, yi) != 0) return 1;
          }
      }
    }
  }

  if(set_text_mode()) return 1;

  if (timer_unsubscribe_int() != 0) return 1;
  if (kbd_unsubscribe_int() != 0) return 1;
  
  return 1;
}

int(video_test_controller)() {
  /* This year you do not need to implement this */
  printf("%s(): under construction\n", __func__);

  return 1;
}
