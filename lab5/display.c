#include <lcom/lcf.h>
#include <machine/int86.h>
#include "display.h"
#include <lcom/vbe.h>

vbe_mode_info_t mode_info;
uint8_t* frame_buffer;


int (set_graphic_mode)(uint16_t mode){
    reg86 reg86;
    reg86.ax = VBE_SET_GRAPHICS_MODE;
    reg86.bx = mode | VBE_LINEAR_BUFFER;
    reg86.intno = 0x10;
    if(sys_int86(&reg86) != 0){
        printf("Error (graphic): sys_int86 failed");
        return 1;
    }
    return 0;
}

int (set_text_mode)(){
    reg86 reg86;
    reg86.ax= VBE_SET_TEXT_MODE;
    reg86.bx = 0x0000;
    reg86.intno = 0x10;
    if(sys_int86(&reg86) != 0){
        printf("Error (text): sys_int86 failed");
        return 1;
    }
    return 0;
}

int (set_frame_buffer)(uint16_t mode) {

    if(vbe_get_mode_info(mode,&mode_info)) return 1;

    unsigned int frame_size = mode_info.XResolution * mode_info.YResolution * ((mode_info.BitsPerPixel + 7)/8);

    struct minix_mem_range phys_adresses;
    phys_adresses.mr_base = mode_info.PyshBasePtr;
    phys_adresses.mr_limit = mode_info.PyshBasePtr + frame_size;

    if(sys_privctl(SELF, SYS_PRIV_ADD_MEM, &phys_adresses)) return 1;

    frame_buffer = vm_map_phys(SELF, phys_adresses.mr_base, frame_size);

    return 0;
}

int (parse_color)(uint32_t color, uint32_t *new_color) {
    if (mode_info.BitsPerPixel == 32) {
        *new_color = color;
    }else {
        *new_color = color & BIT(mode_info.BitsPerPixel) -1;
    }
    return 0;
}

int (draw_pixel)(uint16_t x, uint16_t y, uint32_t color) {

    unsigned int bytes_per_pixel = (mode_info.BitsPerPixel + 7)/8;
    unsigned int frame_position = (mode_info.XResolution * y + x) * bytes_per_pixel;

    if(memcpy(&frame_buffer[frame_position], &color, bytes_per_pixel) == NULL) return 1;
    return 0;
}

int (draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
    for (uint16_t j = y; j < y + height; j++) {
        for (uint16_t i = x; i < x + width; i++) {
            if(draw_pixel(i, j, color)) return 1;
        }
    }
    return 0;
}

uint32_t (set_red)(uint32_t first){
    return ((1 << mode_info.RedMaskSize) - 1) & (first >> mode_info.RedFieldPosition);
}
  
uint32_t (set_green)(uint32_t first){
    return ((1 << mode_info.GreenMaskSize) - 1) & (first >> mode_info.GreenFieldPosition);
}
  
uint32_t (set_blue)(uint32_t first){
    return ((1 << mode_info.BlueMaskSize) - 1) & (first >> mode_info.BlueFieldPosition);
}

uint32_t (direct_mode)(int i, int j, uint8_t step, uint32_t first) {
    uint32_t R = (set_red(first) + j * step) % (1 << mode_info.RedMaskSize);
    uint32_t G = (set_green(first) + i * step) % (1 << mode_info.GreenMaskSize);
    uint32_t B = (set_blue(first) + (i + j) * step) % (1 << mode_info.BlueMaskSize);

    return (R << mode_info.RedFieldPosition) | (G << mode_info.GreenFieldPosition) | (B << mode_info.BlueFieldPosition);
}

uint32_t (indexed_mode)(int i, int j, uint8_t step, uint32_t first, uint8_t no_rectangles) {
    return (first + (i * no_rectangles + j) * step) % (1 << mode_info.BitsPerPixel);
}

int (print_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {

    xpm_image_t img;
    uint32_t *colors = xpm_load(xpm, XPM_INDEXED, &img);


}
