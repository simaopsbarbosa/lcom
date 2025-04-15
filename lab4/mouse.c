#include "mouse.h"

int synch_clock = 0;
uint8_t mouse_hook_id = 12;
MouseData mouse_data = {0,0,0,0};
MousePos mouse_position = {0,0};
bool b1first = true, b2first = true, b3first = true;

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

void (mouse_ih)(){
    uint8_t byte;
    kbc_output_handler(&byte,1);
    if(!mouse_data.synch_complete) {
        mouse_synch_packets(byte);
    }else {
        mouse_handle_byte(byte);
    }
}

void (mouse_synch_packets)(uint8_t byte){
    switch (synch_clock % 3) {
    case 0:
        if (byte & BIT(3)) {
            if(!(b2first || b3first)){
                mouse_data.synch_complete = true;
                mouse_data.byte1 = byte;
                synch_clock = 1;
                return;
            }
        }else {
            b1first = false;
        }
        break;
    case 1:
        if (byte & BIT(3)) {
            if(!(b1first || b3first)){
                mouse_data.synch_complete = true;
                mouse_data.byte1 = byte;
                synch_clock = 1;
                return;
            }
        }else {
            b2first = false;
        }
        break;
    case 2:
        if (byte & BIT(3)) {
            if(!(b1first || b2first)){
                mouse_data.synch_complete = true;
                mouse_data.byte1 = byte;
                synch_clock = 1;
                return;
            }
        }else {
            b3first = false;
        }
        break;
    default:
        printf("Synch not found.");
        break;
    }
    synch_clock++;
    return;
}

void (mouse_handle_byte)(uint8_t byte){
    switch (synch_clock % 3)
    {
    case 0:
        mouse_data.byte1 = byte;
        break;
    case 1:
        mouse_data.byte2 = byte;
        break; 
    case 2: 
        mouse_data.byte3 = byte;
        mouse_update_position();
        break;
    default:
        printf("handle synch not found.");
        break;
    }
    synch_clock++;
    return;
}

void mouse_update_position() {
    mouse_position.x += (mouse_data.byte1 & BIT(2)) ? -mouse_data.byte2 : mouse_data.byte2;
    mouse_position.y -= (mouse_data.byte1 & BIT(3)) ? -mouse_data.byte3 : mouse_data.byte3;
}
