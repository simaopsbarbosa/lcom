#include <lcom/lcf.h>
#include <lcom/lab3.h>
#include <stdbool.h>
#include <stdint.h>

#include "utils.c"

#include "i8254.h"
#include "timer.c"

#include "kbd.h"
#include "i8042.h"
#include "KBC.c"

extern uint32_t sys_inb_count;
extern uint8_t scancode;
extern int counter;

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

void (kbc_ih)(){
  int temp_ih = kbc_output_handler(&scancode);
  return;
}

int(kbd_test_scan)() {
  message msg;
  int ipc_status, r;
  uint8_t irq_set;

  if(kbd_subscribe_int(&irq_set) != 0) {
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
        if (msg.m_notify.interrupts & irq_set) {
          kbc_ih();
          kbd_print_scancode(!(scancode & BIT(7)), scancode == TWO_BYTE_CODE? 2 : 1, &scancode);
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
  if (kbd_print_no_sysinb(sys_inb_count) != 0) {
    printf("Error : Unable to print sys_inb count.");
    return 1;
  }
  return 0;
}

int(kbd_test_poll)() {
  while (scancode != ESC_BREAK_CODE) {
    if(kbc_output_handler(&scancode) == 0){
      kbd_print_scancode(!(scancode & BIT(7)), scancode == TWO_BYTE_CODE? 2 : 1, &scancode);
    }
  }
  
  kbd_print_no_sysinb(sys_inb_count);

  return kbd_enable_interrupts();
}

int(kbd_test_timed_scan)(uint8_t n) {
  message msg;
  int ipc_status, r, secs = 0;
  uint8_t irq_set_kbd, irq_set_timer;

  if(kbd_subscribe_int(&irq_set_kbd) != 0) {
    printf("Error : Unable to subscribe to kbd");
    return 1;
  }
  if(timer_subscribe_int(&irq_set_timer) != 0){
    printf("Error : Unable to subscribe to timer");
    return 1;
  }

  while (scancode != ESC_BREAK_CODE && secs < n) {
    if((r = driver_receive(ANY,&msg,&ipc_status)) != 0){
      printf("Error : driver recieve failed with %d",r);
      return 1;
    }

    if(is_ipc_notify(ipc_status)){
      switch (_ENDPOINT_P(msg.m_source)) {
      case HARDWARE:
        if (msg.m_notify.interrupts & irq_set_kbd) {
          kbc_ih();
          kbd_print_scancode(!(scancode & BIT(7)), scancode == TWO_BYTE_CODE? 2 : 1, &scancode);
          counter = 0;
          secs = 0;
        } else if(msg.m_notify.interrupts & irq_set_timer) {
          timer_int_handler();
          if(counter % 60 == 0 && counter == 0) secs++;
        }
      break;
      default:
      break;  
      } 
    }
  }

  if(kbd_unsubscribe_int() != 0) {
    printf("Error : Unable to unsubscribe to kbd.");
    return 1;
  }

  if(timer_unsubscribe_int() != 0) {
    printf("Error : Unable to unsubscribe to timer.");
    return 1;
  }

  if (kbd_print_no_sysinb(sys_inb_count) != 0) {
    printf("Error : Unable to print sys_inb count.");
    return 1;
  }
  return 0;
}