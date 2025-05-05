#include <lcom/lcf.h>
#include "KBC.h"

uint8_t scancode;

int kbc_read_status(uint8_t *status) {
    return util_sys_inb(KBC_STAT_REG, status);
}

int kbc_read_out_buf(uint8_t status, uint8_t *output, uint8_t mouse){
    if((status & OUT_BUF_FULL) != 0){
        if(util_sys_inb(KBC_OUT_BUF_REG, output) != 0){
            printf("Error: READ OUT BUF Unable to read data.");
            return 1;
        }
        if((status & PARITY_ERROR) != 0){
            printf("Error: READ OUT BUF Parity error.");
            return 1;
        }
        if ((status & TIMEOUT_ERROR) != 0){
            printf("Error: READ OUT BUF Timeout error.");
            return 1;
        }
        if(((status & IS_MOUSE_DATA) ? 1 : 0) != mouse) {
            printf("Error: READ OUT BUF Non expeted mouse value.");
        }
        return 0;
    }
    return 1;
}

int kbc_output_handler(uint8_t *output, uint8_t mouse){
    uint8_t status;
    uint8_t attempts = KBC_ATTEMPTS;
    while (attempts) {
        if(kbc_read_status(&status) == 0){
            if (kbc_read_out_buf(status, output, mouse) == 0) {
                return 0;
            }
        }
    }
    tickdelay(micros_to_ticks(KBC_DELAY));
    attempts--;
    return 1;
}

int (kbc_issue_command)(uint8_t cmd){
    uint8_t status;
    int attempts = KBC_ATTEMPTS;
    while (attempts) {
        if(kbc_read_status(&status) != 0){
            printf("Error : ISSUE COMMAND Could not status.");
            return 1;
        }
        if(!(status & IN_BUF_FULL)) {
            if(sys_outb(KBC_STAT_REG,cmd) != 0){
                printf("Error : ISSUE COMMAND Could not write command.");
                return 1;
            }
            return 0;
        }
        tickdelay(micros_to_ticks(KBC_DELAY));
        attempts--;
    }
    return 0;
}

int (kbc_read_command)(uint8_t *cmd_byte, uint8_t mouse){
    if(kbc_issue_command(KBC_READ_COMMAND) != 0) {
        printf("Error : READ COMMAND Could not issue command.");
        return 1;
    }
    kbc_output_handler(cmd_byte, mouse);
    return 0;
}

int (kbc_write_command)(uint8_t write_cmd ,uint8_t cmd_byte){
    if(kbc_issue_command(write_cmd)!= 0) {
        printf("Error : WRITE COMMAND Could not issue command.");
        return 1;
    }
    if(sys_outb(KBC_ARG_REG, cmd_byte) != 0) {
        printf("Error : WRITE COMMAND Could not write argument.");
        return 1;
    }
    return 0;
}
