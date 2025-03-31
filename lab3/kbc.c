#include "kbc.h"

int (read_kbc_status)(uint8_t *status){
    return util_sys_inb(KBC_STATUS_REG, status);
}

int (read_kbc_output)(uint8_t port, uint8_t *output, uint8_t mouse){
    uint8_t status;
    uint8_t attempts = 10;

    while(attempts ){
        if(read_kbc_status(&status) != 0) { //read status register
            printf("Error: Status not available.\n");
        return 1;
        }

        if((status & BIT(0)) != 0){   //output buffer is full, reads the output buffer

            if(util_sys_inb(port, output) != 0) { //read data from output buffer (checks for errors)
                printf("Error: Output not available.\n");
                return 1;
            }
        

            if((status & BIT(7)) != 0){   //check for parity error
                printf("Error: Parity error.\n");
                return 1;
            }

            if((status & BIT(6)) != 0){   //check for timeout error
                printf("Error: Timeout error.\n");
                return 1;
            }

            if (mouse && !(status & BIT(5))){ //check if it is a mouse output
                printf("Error: Mouse output not found.\n");
                return 1;
            }

            if (!mouse && (status & BIT(5))){ //check if it is a keyboard output
                printf("Error: Keyboard output not found.\n");
                return 1;
            }

            return 0; //success: correct output read without errors (timeout or parity)

        }
        tickdelay(micros_to_ticks(20000)); //wait for the output buffer to be full
        attempts--;

    }
    return 1;
}

int write_kbc_command(uint8_t port, uint8_t commandByte){
    uint8_t status;
    uint8_t attempts = MAX_ATTEMPTS;

    while(attempts){
        if(read_kbc_status(&status) != 0) { //read status register
            printf("Error: Status not available.\n");
            return 1;
        }

        if((status & FULL_IN_BUFFER) == 0){ //check if input buffer is empty
            if(sys_outb(port, commandByte) != 0) {
                printf("Error: Couldn't write commandByte\n");
                return 1;
            }
            return 0; //success: command written to the input buffer
        }
        tickdelay(micros_to_ticks(WAIT_KBC)); //wait for the input buffer to be empty
        attempts--;
    }
    return 1;
}