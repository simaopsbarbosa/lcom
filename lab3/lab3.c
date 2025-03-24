#include <lcom/lcf.h>

#include <lcom/lab3.h>

#include <stdbool.h>
#include <stdint.h>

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

//Function used to test that code is able to read the scancodes from the KBC using interrupt handler (IH)
int(kbd_test_scan)() {

    int ipc_status; //used to store status of IPC messages
    message msg; //used to store messages received from IPC System
    uint8_t irq_set; //variable that holds the bitmask for keyboard interrupt

    if (keyboard_subscribe_int(&irq_set) != 0) { //subscribe to keyboard interrupts (irq_set passed by reference to store bitmask)
        return 1;
    }

    while(scancode != BREAK_ESC){ //stop when breakcode of ESC key obtained (release ESC key)
        if(driver_receive(ANY, &msg, &ipc_status) != 0){ //driver_receiver receives messages from IPC
            printf("ERROR");
            continue;
        }

        if (is_ipc_notify(ipc_status)) { //check if received message is a notification
            switch (_ENDPOINT_P(msg.m_source)) { //checks source of the message
                case HARDWARE:
                    if (msg.m_notify.interrupts & irq_set) { //if its hardware interrupt and the bitmask matches irq_set: call keyboard interrupt handler KBC_ih()
                        kbc_ih(); //increment counter_KBC and update scancode
                        kbd_print_scancode(!(scancode & MAKE_CODE), scancode == TWO_BYTES ? 2 : 1, &scancode);
                    }
            }
        }
    }

    //unsubscribe from keyboard interrupts
    if(keyboard_unsubscribe_int() != 0) return 1;

    //print number of sys_inb calls
    if (kbd_print_no_sysinb(counter_KBC) != 0) return 1;

    return 0;

}


int(kbd_test_poll)() {
  /* To be completed by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int(kbd_test_timed_scan)(uint8_t n) {
  /* To be completed by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}