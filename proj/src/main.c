#include <lcom/lcf.h>
#include "controllers/KBC/keyboard.h"
#include "controllers/KBC/mouse.h"
#include "controllers/timer/timer.h"
#include "controllers/video/video.h"
#include "utils/modes.h"

bool running = true;
extern uint8_t scancode;
extern uint32_t counter;
extern uint8_t frame_counter;
int mode = PLAYER_MENU;

void mode0_draw() {}
void mode1_draw() {}
void mode2_draw() {}
void mode3_draw() {}
void mode4_draw() {}

extern void (*draw_ih_array[5])();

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

int (proj_main_loop)() {
    int ipc_status;
    uint8_t irq_kb = 2, irq_mouse = 12, irq_timer = 0;
    message msg;

    if (mouse_write_command(MOUSE_ENABLE_DATA_REPORT) != 0) {return 1;}
    
    if (mouse_subscribe_int(&irq_mouse) != 0) {return 1;}
    if (keyboard_subscribe_interrupts(&irq_kb) != 0) {return 1;}
    if (timer_subscribe_int(&irq_timer) != 0) {return 1;}

    if (timer_set_frequency(0, 60) != 0) {return 1;}

    if (get_frame_buffer(0x115) != 0) {return 1;}
    if (enable_graphic_mode(0x115) != 0) {return 1;}

    while (running) {
        if (driver_receive(ANY, &msg, &ipc_status) != 0) {
            printf("[ERROR] driver_receive() failed \n");
            continue;
        }

        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
                case HARDWARE:
                    if (msg.m_notify.interrupts & irq_kb) {
                        kbc_ih();
                        keyboard_ih_array[mode]();
                    }
                    if (msg.m_notify.interrupts & irq_mouse) {
                        mouse_ih();
                        mouse_ih_array[mode]();
                    }
                    if (msg.m_notify.interrupts & irq_timer) {
                        timer_int_handler();
                        draw_ih_array[mode](); // Mode specific drawing function

                        // Draw mouse (if needed)
                        //Page flipping 

                    }
                    break;
                default:
                    break;
            }
        }
    }

    if(mouse_unsubscribe_int() != 0) {return 1;}
    if(mouse_write_command(MOUSE_DISABLE_DATA_REPORT) != 0) {return 1;}
    if(timer_unsubscribe_int() != 0) {return 1;}
    if(keyboard_unsubscribe_interrupts() != 0) {return 1;}
    if(vg_exit() != 0) {return 1;}
    return 0;
}
