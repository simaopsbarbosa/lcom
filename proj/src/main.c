#include <lcom/lcf.h>
#include "controllers/KBC/keyboard.h"
#include "controllers/KBC/mouse.h"
#include "controllers/timer/timer.h"
#include "controllers/video/video.h"


extern uint8_t scancode;
extern uint8_t frame_counter;
extern vbe_mode_info_t mode_info;


int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/proj/debug/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/proj/debug/output.txt");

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

  static xpm_row_t const xpm[] = {
  "64 64 9",
  "  0",
  ". 15",
  "+ 8",
  "@ 14",
  "# 4",
  "$ 6",
  "% 7",
  "& 9",
  "* 1",
  "                                                                ",
  "                                                                ",
  "                           +#++#&+#+                            ",
  "                        +..%......&.+++                         ",
  "                     #...+..+.+.+.#.+.+++                       ",
  "                    .*#%..+.%.&.#*+.#%.++++                     ",
  "                  #.+.#*#%..+.#*#.%#*#+.++++                    ",
  "                 .&.%......#*#.%.+.#&.+%#%++++                  ",
  "                #*#..........+.+.+.+.+.++#+++++                 ",
  "               &#.+..........%.+.&#*#&#*.+&+++++                ",
  "              +.+.............#*#.+.......#++++++               ",
  "             #+.+..............+.+..........+++++               ",
  "            +&.+%..............%+............+++++              ",
  "            ++.+#.............................+++++             ",
  "           ++.+%.............#..#..#..........+++++             ",
  "          +++.++%..........#    .    #........++++++            ",
  "          ++++.+...........#   .     #.....%..+++++++           ",
  "          ++%+#+&..........#   .     #........+++++++           ",
  "         +++#*+#..%.........#  .    #........%+++++++           ",
  "         ++++%+++..%..%......#.#..#...%..%#..+++++++++          ",
  "        +++++#+&+#.......%..................++++++++++          ",
  "        ++++*++.+++.%.#...@@@@@@@@@@@@...%.+++++++++++          ",
  "        +++++#+++%#$#.&.+.%@@@@@@@@@@...#++++++++++++++         ",
  "        +++++&+.++++*.#.....@@@@@@@@......+++++++++&+++         ",
  "       ++++++++++%#%....%....@@@@@@........+++++++++++%         ",
  "       +++++++++++#...........@@@@@.........+++++++++++         ",
  "       ++++++++++..............@@@...........+++++++++++        ",
  "      +++++++++++...............@.............+++++%+++++       ",
  "    ++++++++++++.....................%.........+++++++++++      ",
  "   ++++++++++++%.........................%..%..%++++%++++++     ",
  "  +++++++++++++...............................#.++++++++++++    ",
  " +++++++++++++%..%.........................#.....++++++++++++   ",
  "++++++++++++++........................%..%..%.+.%++%++++++++++  ",
  "++++++++++++++...................................#++%++++++++++ ",
  "    +++++++++...%..%.....................%.+.%#.%.++++++        ",
  "       ++++++%....................%...........$.#.#+#%+         ",
  "       +++++#........................%..#..+.#.%$%+&+++         ",
  "        ++++&.#.%..%....................%...*#.#...+#++         ",
  "        ++++..%...........................%..%.+.+.+&++         ",
  "        +++++...%.....%.........%...%..+..#.#..#.%.+#+          ",
  "        ++++..#...%......%...............&.*.+.*#$#&++          ",
  "         +++..*#...%.........%.....#..%...#.%.#%.+..++          ",
  "         +++.#...#..............%...%..#..&.#*#.+.+++           ",
  "          ++.%.&...%..%..%..........#..*#..+..+.#%.++           ",
  "          ++..#..+..........%...%..$..%..+..&#*.+.+++           ",
  "           +*.+.....%............#..$.#...+.#.+.+%.+            ",
  "           +...%.+.#..%.%..#.%.#..%.#.*#%..&.+.+.+++            ",
  "            +.+.......#..%.....%...%.#..&#$#%.+.+.+             ",
  "            #..%#*#%....#..+..$..+..+.&#.+.+.+%+#&              ",
  "             +.....#*#$.+...%.#...+....+.%#*#.+.+               ",
  "              +.+.&..%..%.+.#.&.+..&#+.+.+.+.++++               ",
  "               %..+.#.+.+.+.*#..%#.$.+.&#*#&#%.+                ",
  "                +.%#*#%#$.%#.+.+.+.+%#$#+%#*+++                 ",
  "                 @#.#$#%++.+.%.+.&.#*#%+#$##$#                  ",
  "          .@.@@@@@@@@@@$#.++.+.#.+.+%#$......@@@@@@@            ",
  "        @@@@@.@.@@@@@@@@@$.+$#&+.+.+@@..@....@.@@@$@@$          ",
  "       @@@@@@.@@.@$@$@$$@$@+%#$#&#+@@.@..@@.@.@@$@@$$$$+        ",
  "      @@@@@@@@@@@@@$@$@$@$$$+%+.+%$$@@$@@.@.@$@$@$$@$$$$        ",
  "       @@@@$@$@$@$$@$$$$$$$#++++++#$@$@$$$$@$$@$$$$$$$$+        ",
  "        @$@@$@$@$@$$$$$$$$          $$$$@$$$$$$$$$$$$$+         ",
  "          $$@$$$$$$$$$$$               $$$$$$$$$$$$+            ",
  "                                                                ",
  "                                                                ",
  "                                                                "};

  uint16_t xi = 40;
  uint16_t yi = 40;
  uint16_t xf = 900;
  uint16_t yf = 40;
  int16_t speed = 10;
  uint8_t fr_rate = 60;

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

  if (vg_draw_xpm((xpm_map_t)xpm, xi, yi) != 0) {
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

            if (vg_draw_xpm((xpm_map_t)xpm, x, y) != 0) {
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
