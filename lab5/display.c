#include <lcom/lcf.h>
#include <machine/int86.h>
#include <lcom/vbe.h>
#include "display.h"
#include "color.h"

vbe_mode_info_t mode_info;
uint8_t* frame_buffer;

int (set_graphic_mode)(uint16_t mode) {
    struct reg86 reg86;
    memset(&reg86, 0, sizeof(reg86));
    reg86.ax = VBE_SET_GRAPHICS_MODE;
    reg86.bx = mode | VBE_LINEAR_BUFFER;
    reg86.intno = 0x10;
    if (sys_int86(&reg86) != 0) {
        printf("Error (graphic): sys_int86 failed\n");
        return 1;
    }
    return 0;
}

int (set_text_mode)() {
    struct reg86 reg86;
    memset(&reg86, 0, sizeof(reg86));
    reg86.ax = VBE_SET_TEXT_MODE;
    reg86.bx = 0x0000;
    reg86.intno = 0x10;
    if (sys_int86(&reg86) != 0) {
        printf("Error (text): sys_int86 failed\n");
        return 1;
    }
    return 0;
}

int (set_frame_buffer)(uint16_t mode) {
    if (vbe_get_mode_info(mode, &mode_info)) return 1;

    struct minix_mem_range phys_adresses;
    phys_adresses.mr_base = mode_info.PhysBasePtr;

    unsigned int frame_size = mode_info.XResolution * mode_info.YResolution * ((mode_info.BitsPerPixel + 7) / 8);
    phys_adresses.mr_limit = mode_info.PhysBasePtr + frame_size;

    if (sys_privctl(SELF, SYS_PRIV_ADD_MEM, &phys_adresses)) return 1;

    frame_buffer = vm_map_phys(SELF, (void*)phys_adresses.mr_base, frame_size);
    if (frame_buffer == NULL) return 1;

    return 0;
}

int (draw_pixel)(uint16_t x, uint16_t y, uint32_t color) {
    if (x >= mode_info.XResolution || y >= mode_info.YResolution) return 1;

    unsigned int bytes_per_pixel = (mode_info.BitsPerPixel + 7) / 8;
    unsigned int frame_position = (mode_info.XResolution * y + x) * bytes_per_pixel;

    if (memcpy(&frame_buffer[frame_position], &color, bytes_per_pixel) == NULL) return 1;
    return 0;
}

int (draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
    for (uint16_t j = y; j < y + height; j++) {
        for (uint16_t i = x; i < x + width; i++) {
            if (draw_pixel(i, j, color)) return 1;
        }
    }
    return 0;
}

int (print_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {
    xpm_image_t img;
    uint8_t *colors = xpm_load(xpm, XPM_INDEXED, &img);
    if (!colors) return 1;

    for (int j = 0; j < img.height; j++) {
        for (int i = 0; i < img.width; i++) {
            if (draw_pixel(x + i, y + j, *colors) != 0) return 1;
            colors++;
        }
    }
    return 0;
}
