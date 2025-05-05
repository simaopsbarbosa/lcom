// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>
#include "lcom/lab4.h"

#include <stdint.h>
#include <stdio.h>
#include "mouse.h"
#include "KBC.h"
#include "kbd.h"

extern uint8_t mouse_hook_id;
extern struct packet mouse_packet;
extern uint8_t synch_clock;
extern bool synch_complete;
extern int counter;

// Any header files included below this line should have been created by you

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


int (mouse_test_packet)(uint32_t cnt) {
  message msg;
  int ipc_status, r;
  uint8_t irq_set;

  if(mouse_enable_data_reporting() != 0) return 1;

  if(mouse_subscribe_int(&irq_set) != 0) return 1;

  while (cnt > 0) {

    if ((r = driver_receive(ANY,&msg,&ipc_status)) != 0) {
      printf("Error : %d",r);
      return 1;
    }

    if(is_ipc_notify(ipc_status)){
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          if (msg.m_notify.interrupts & irq_set) {
            mouse_ih();
            if (synch_clock == 0 && synch_complete) {
              mouse_print_packet(&mouse_packet);
              cnt--;
            }
          }
        break;
        default:
        break;
      }
    }
  }

  if(mouse_write(DISABLE_DATA_REPORT) != 0){
    return 1;
  }

  if (mouse_unsubscribe_int() != 0) {
    return 1;
  }
  
  return 0;
}

int (mouse_test_async)(uint8_t idle_time) {
  message msg;
  int ipc_status, r;
  uint8_t seconds = 0;
  uint8_t irq_set_mouse = 0, irq_set_timer = 0;
  uint16_t timer_freq = sys_hz();

  if(mouse_enable_data_reporting() != 0){return 1;}

  if(mouse_subscribe_int(&irq_set_mouse) != 0){return 1;}

  if(timer_subscribe_int(&irq_set_timer) != 0){return 1;}

  while (seconds < idle_time) {

    if ((r = driver_receive(ANY,&msg,&ipc_status)) != 0) {
      printf("Error : %d",r);
      return 1;
    }

    if(is_ipc_notify(ipc_status)){
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          if(msg.m_notify.interrupts & irq_set_timer) {
            timer_int_handler();
            if(counter % timer_freq == 0 && counter != 0) seconds++;
          }

          if (msg.m_notify.interrupts & irq_set_mouse) {
            mouse_ih();
            if (synch_clock == 0 && synch_complete) {
              mouse_print_packet(&mouse_packet); 
            }
            seconds = 0;
            counter = 0;
          }
        break;
        default:
        break;
      }
    }
  }

  if(mouse_write(DISABLE_DATA_REPORT) != 0) {
    return 1;
  }

  if(timer_unsubscribe_int() != 0){
    return 1;
  }

  if (mouse_unsubscribe_int() != 0) {
    return 1;
  }
  
  return 0;
}

typedef enum {
  START,
  UP,
  VERTEX,
  DOWN,
  END
} State;

State state = START;
uint16_t x_len_total;
void (update_state_machine)(uint8_t tolerance, uint8_t x_len) {
  int16_t dx = mouse_packet.delta_x;
  int16_t dy = mouse_packet.delta_y;

  switch (state) {

    case START:
      if (mouse_packet.lb && !mouse_packet.rb && !mouse_packet.mb) {
        state = UP;
        x_len_total = 0; 
      }
      break;

    case UP:
      if (mouse_packet.lb && !mouse_packet.rb && !mouse_packet.mb) {
        // movimento é aproximadamente "para cima"
        if ((dx >= -tolerance) && (dy >= -tolerance) && (abs(dy) > abs(dx))) {
          x_len_total += dx;
        } else if (abs(dx) > tolerance || abs(dy) > tolerance) {
          state = START;
        }
      } else if (!mouse_packet.lb && !mouse_packet.rb && !mouse_packet.mb) {
        // Transição para vértice (liberou botão esquerdo)
        if (x_len_total >= x_len)
          state = VERTEX;
        else
          state = START;
      } else {
        state = START;  // clique inválido
      }
      break;

    case VERTEX:
      if (!mouse_packet.lb && !mouse_packet.rb && !mouse_packet.mb) {
        // Apenas movimentos residuais permitidos
        if (abs(dx) > tolerance || abs(dy) > tolerance) {
          state = START;
        }
      } else if (!mouse_packet.lb && mouse_packet.rb && !mouse_packet.mb) {
        state = DOWN;
        x_len_total = 0;
      } else {
        state = START;
      }
      break;

    case DOWN:
      if (mouse_packet.rb && !mouse_packet.lb && !mouse_packet.mb) {
        // Verifica se movimento é aproximadamente "para baixo"
        if ((dx >= -tolerance) && (dy <= tolerance) && (abs(dy) > abs(dx))) {
          x_len_total += dx;
        } else if (abs(dx) > tolerance || abs(dy) > tolerance) {
          state = START;
        }
      } else if (!mouse_packet.rb && !mouse_packet.lb && !mouse_packet.mb) {
        // Soltou botão direito
        if (x_len_total >= x_len)
          state = END;
        else
          state = START;
      } else {
        state = START;
      }
      break;

    case END:
      // Gesto reconhecido com sucesso!
      break;
  }
}

int (mouse_test_gesture)(uint8_t x_len, uint8_t tolerance) {
  message msg;
  int ipc_status, r;
  uint8_t irq_set;

  if(mouse_enable_data_reporting() != 0) return 1;

  if(mouse_subscribe_int(&irq_set) != 0) return 1;

  while (state != END) {

    if ((r = driver_receive(ANY,&msg,&ipc_status)) != 0) {
      printf("Error : %d",r);
      return 1;
    }

    if(is_ipc_notify(ipc_status)){
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          if (msg.m_notify.interrupts & irq_set) {
            mouse_ih();
            if (synch_clock == 0 && synch_complete) {
              mouse_print_packet(&mouse_packet);
              update_state_machine(tolerance, x_len);
            }
          }
        break;
        default:
        break;
      }
    }
  }

  if(mouse_write(DISABLE_DATA_REPORT) != 0){
    return 1;
  }

  if (mouse_unsubscribe_int() != 0) {
    return 1;
  }
  
  return 0;
}

int (mouse_test_remote)(uint16_t period, uint8_t cnt) {
    /* This year you need not implement this. */
    printf("%s(%u, %u): under construction\n", __func__, period, cnt);
    return 1;
}
