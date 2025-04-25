#include <lcom/lcf.h>

#include <stdint.h>
#include <stdio.h>

// Any header files included below this line should have been created by you
#include "KBC.h"
#include "i8042.h"
#include "i8254.h"
#include "mouse.h"
#include "timer.c"

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need/ it]
  lcf_trace_calls("/home/lcom/labs/lab4/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab4/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

extern struct packet pp;
extern uint8_t current_mouse_byte_index;
extern uint32_t count_timer;

int(mouse_test_packet)(uint32_t cnt) {
  uint8_t mask_mouse;
  int ipc_status;
  message msg;

  // configure mouse (subscribe interrupts and enable data reporting)
  if (mouse_write_command(MOUSE_ENABLE_DATA_REPORT) != 0) {
    return 1;
  }
  if (mouse_subscribe_int(&mask_mouse) != 0) {
    return 1;
  }

  while (cnt) { // recieve cnt packets
    if (driver_receive(ANY, &msg, &ipc_status) != 0) {
      printf("[ERROR] can't receive message\n");
      continue;
    }

    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          if (msg.m_notify.interrupts & mask_mouse) {
            mouse_ih();
            mouse_sync();
            if (current_mouse_byte_index == 3) { // 3 bytes from same packet
              // parse the bytes into a packet
              generate_packet();
              // print the packet in user friendly way
              mouse_print_packet(&pp);
              current_mouse_byte_index = 0;
              cnt--;
            }
          }
          break;
      }
    }
  }

  // reset mouse (unsubscribe interrupts and disable data reporting)
  if (mouse_unsubscribe_int() != 0) {
    return 1;
  }
  if (mouse_write_command(MOUSE_DISABLE_DATA_REPORT) != 0) {
    return 1;
  }

  return 0;
}

int(mouse_test_async)(uint8_t idle_time) {
  uint8_t mask_mouse = 0;
  uint8_t mask_timer = 0;
  int ipc_status;
  message msg;
  uint8_t timer_freq = sys_hz();
  uint8_t seconds = 0;

  if (mouse_write_command(MOUSE_ENABLE_DATA_REPORT) != 0) {
    return 1;
  }
  if (mouse_subscribe_int(&mask_mouse) != 0) {
    return 1;
  }
  if (timer_subscribe_int(&mask_timer) != 0) {
    return 1;
  }

  while (idle_time > seconds) {
    if (driver_receive(ANY, &msg, &ipc_status) != 0) {
      printf("[ERROR] can't receive message\n");
      continue;
    }

    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          if (msg.m_notify.interrupts & mask_timer) { // timer
            timer_int_handler();
            if (count_timer % timer_freq == 0) {
              seconds++;
            }
          }
          if (msg.m_notify.interrupts & mask_mouse) { // mouse
            mouse_ih();
            mouse_sync();
            if (current_mouse_byte_index == 3) { // 3 bytes from same packet
              // parse the bytes into a packet
              generate_packet();
              // print the packet in user friendly way
              mouse_print_packet(&pp);
              current_mouse_byte_index = 0;
            }
            seconds = 0;
            count_timer = 0; 
          }
      }
    }
  }

  // reset timer and mouse
  if (mouse_unsubscribe_int() != 0) {
    return 1;
  }
  if (mouse_write_command(MOUSE_DISABLE_DATA_REPORT) != 0) {
    return 1;
  }
  if (timer_unsubscribe_int() != 0) {
    return 1;
  }

  return 0;
}

int(mouse_test_gesture)(uint8_t x_len, uint8_t tolerance) {
  /* To be completed */
  printf("%s: under construction\n", __func__);
  return 1;
}

int(mouse_test_remote)(uint16_t period, uint8_t cnt) {
  /* This year you need not implement this. */
  printf("%s(%u, %u): under construction\n", __func__, period, cnt);
  return 1;
}
