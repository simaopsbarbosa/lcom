#include <lcom/lcf.h>

#include <lcom/lab3.h>

#include <stdbool.h>
#include <stdint.h>

#include "KBC.h"
#include "i8042.h"
#include "keyboard.h"
#include "timer.c"

extern uint32_t counter_KBC;
extern uint32_t count_timer;
extern uint8_t scancode;

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/lab3/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab3/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int(kbd_test_scan)() {
  int ipc_status;
  uint8_t irq_set;
  message msg;

  // subscribe keyboard interrupts
  if (keyboard_subscribe_interrupts(&irq_set) != 0) {
    return 1;
  }

  // loop until ESC key is pressed
  while (scancode != ESC_KEY) {
    // receive messages from the driver
    if (driver_receive(ANY, &msg, &ipc_status) != 0) {
      printf("[ERROR] can't receive message\n");
      continue;
    }

    // check if it's a hardware interrupt notification
    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
      case HARDWARE:
        // check if it's a keyboard interrupt
        if (msg.m_notify.interrupts & irq_set) {
          kbc_ih(); // handle keyboard interrupt
          // print the scancode
          if (kbd_print_scancode(!(scancode & MAKE_CODE), scancode == TWO_BYTES ? 2 : 1,
                                 &scancode) != 0) {
            printf("[ERROR] can't print scancode\n");
          }
        }
      }
    }
  }

  // unsubscribe keyboard interrupts
  if (keyboard_unsubscribe_interrupts() != 0) {
    printf("[ERROR] can't unsubscribe keyboard interrupts\n");
    return 1;
  };
  // print the number of sysinb calls
  if (kbd_print_no_sysinb(counter_KBC) != 0) {
    printf("[ERROR] can't print number of sysinb calls\n");
    return 1;
  };

  return 0;
}

int(kbd_test_poll)() {

  // loop until ESC key is pressed
  while (scancode != ESC_KEY) {
    // read scancode from the output buffer
    if (KBC_read_output(KBC_OUT_CMD, &scancode, 0) != 0) {
      continue;
    }
    // print the scancode
    if (kbd_print_scancode(!(scancode & MAKE_CODE), scancode == TWO_BYTES ? 2 : 1, &scancode) !=
        0) {
      printf("[ERROR] can't print scancode\n");
    }
  }

  // print the number of sysinb calls
  if (kbd_print_no_sysinb(counter_KBC) != 0) {
    printf("[ERROR] can't print number of sysinb calls\n");
    return 1;
  };
  // restore keyboard to default state
  return keyboard_restore();
}

int(kbd_test_timed_scan)(uint8_t n) {

  int ipc_status;
  int timer = 0; // time, in seconds
  uint8_t irq_timer;
  uint8_t irq_kbc;
  message msg;

  if (timer_subscribe_int(&irq_timer) != 0) {
    printf("[ERROR] Can't subscribe to timer\n");
    return 1;
  }

  if (keyboard_subscribe_interrupts(&irq_kbc) != 0) {
    printf("[ERROR] Can't subscribe to keyboard\n");
    return 1;
  }

  while (!(timer >= n || scancode == ESC_KEY)) {

    if (driver_receive(ANY, &msg, &ipc_status) != 0) {
      printf("[ERROR] can't receive message\n");
      continue;
    }

    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
      case HARDWARE:
        if (msg.m_notify.interrupts & irq_kbc) { // keyboard interrupt
          kbc_ih();
          kbd_print_scancode(!(scancode & MAKE_CODE), scancode == TWO_BYTES ? 2 : 1, &scancode);
          timer = 0;
          count_timer = 0;
        }
        if (msg.m_notify.interrupts & irq_timer) { // timer interrrupt
          timer_int_handler();
          if (count_timer % 60 == 0)
            timer++;
        }
      }
    }
  }

  // unsubscribe keyboard interrupts
  if (keyboard_unsubscribe_interrupts() != 0) {
    printf("[ERROR] can't unsubscribe keyboard interrupts\n");
    return 1;
  };

  // unsubscribe timer interrupts
  if (timer_unsubscribe_int() != 0) {
    printf("[ERROR] can't unsubscribe timer interrupts\n");
    return 1;
  };

  // print the number of sysinb calls
  if (kbd_print_no_sysinb(counter_KBC) != 0) {
    printf("[ERROR] can't print number of sysinb calls\n");
    return 1;
  };

  return 0;
}
