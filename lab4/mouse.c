#include <lcom/lcf.h>
#include "mouse.h"
#include "KBC.h"

int mouse_hook_id = 3;
struct packet mouse_packet;
uint8_t current_byte;
uint8_t synch_clock = 0;
bool b1first = true, b2first = true, b3first = true, synch_complete = false; 

int (mouse_subscribe_int)(uint8_t *bit_no){
    if (bit_no == NULL) {
        return 1;
    }
    *bit_no = BIT(mouse_hook_id);
    if(sys_irqsetpolicy(MOUSE_IRQ,IRQ_REENABLE | IRQ_EXCLUSIVE, &mouse_hook_id) != 0) {
        return 1;
    }
    return 0;
}

int (mouse_unsubscribe_int)(){
    if(sys_irqrmpolicy(&mouse_hook_id) != 0){
        return 1;
    }
    return 0;
}

void (update_synch_clock)(){
    if (synch_clock >= 2) {
        synch_clock = 0;
    }else{
        synch_clock++;
    }
    
}

 /*
void (mouse_synch_packets)(){
    kbc_output_handler(&current_byte,1);    
    switch (synch_clock) {
    case 0:
        if ((current_byte & BIT(3)) && b1first) {
            if(!(b2first || b3first)){
                synch_complete = true;
                mouse_packet.bytes[0] = current_byte;
                synch_clock = 1;
                return;
            }
        }else {
            b1first = false;
            update_synch_clock();
        }
        break;
    case 1:
        if ((current_byte & BIT(3)) && b2first) {
            if(!(b1first || b3first)){
                synch_complete = true;
                mouse_packet.bytes[0] = current_byte;
                synch_clock = 1;
                return;
            }
        }else {
            b2first = false;
            update_synch_clock();
        }
        break;
    case 2:
        if ((current_byte & BIT(3)) && b3first) {
            if(!(b1first || b2first)) {
                synch_complete = true;
                mouse_packet.bytes[0] = current_byte;
                synch_clock = 1;
                return;
            }
        }else {
            b3first = false;
            update_synch_clock();
        }
        break;
    default:
        printf("Synch not found.");
        break;
    }
    return;
}
*/

void (mouse_synch_packets)() {
    if((synch_clock == 0) && (current_byte & FIRST_BYTE)) {
        mouse_packet.bytes[0] = current_byte;
        synch_complete = true;
    } else if(synch_clock > 0) {
        mouse_packet.bytes[synch_clock] = current_byte;
    }
    update_synch_clock();
    return;
}    


void (mouse_handle_byte)(){
    switch (synch_clock)
    {
    case 0:
        mouse_packet.bytes[0] = current_byte;
        break;
    case 1:
        mouse_packet.bytes[1] = current_byte;
        break; 
    case 2: 
        mouse_packet.bytes[2] = current_byte;
        mouse_fill_packet();
        break;
    default:
        printf("handle synch not found.");
        break;
    }
    update_synch_clock();
    return;
}

void (mouse_fill_packet)() {
  mouse_packet.lb = mouse_packet.bytes[0] & MOUSE_LB;
  mouse_packet.mb = mouse_packet.bytes[0] & MOUSE_MB;
  mouse_packet.rb = mouse_packet.bytes[0] & MOUSE_RB;
  mouse_packet.x_ov = mouse_packet.bytes[0] & MOUSE_X_OVERFLOW;
  mouse_packet.y_ov = mouse_packet.bytes[0] & MOUSE_Y_OVERFLOW;
  mouse_packet.delta_x = (mouse_packet.bytes[0] & MOUSE_X_SIGNAL) ? (0xFF00 | mouse_packet.bytes[1]) : mouse_packet.bytes[1];
  mouse_packet.delta_y = (mouse_packet.bytes[0] & MOUSE_Y_SIGNAL) ? (0xFF00 | mouse_packet.bytes[2]) : mouse_packet.bytes[2];
}

int (mouse_write)(uint8_t command) {
    uint8_t response = 0;
    int attempts = KBC_ATTEMPTS;

    while (attempts--) {
        if (kbc_issue_command(WRITE_BYTE_MOUSE) != 0) {
            printf("mouse_write: Failed to issue WRITE_BYTE_MOUSE.\n");
            return 1;
        }

        if (sys_outb(KBC_ARG_REG, command) != 0) {
            printf("mouse_write: Failed to send mouse command byte.\n");
            return 1;
        }

        if (kbc_output_handler(&response, 1) != 0) {
            printf("mouse_write: Failed to read mouse response.\n");
            return 1;
        }

        if (response == ACK)
            return 0;
        else if (response == NACK)
            continue; 
        else {
            printf("mouse_write: Invalid mouse response 0x%X.\n", response);
            return 1;
        }
    }
    return 1;
}


void (mouse_ih)() {
    kbc_output_handler(&current_byte,1);
    if (synch_complete) {
      mouse_handle_byte();
    }else {
      mouse_synch_packets();
    }
    return;
}
