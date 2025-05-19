#include <lcom/lcf.h>
#include "color.h"

extern vbe_mode_info_t mode_info;

ColorFormat get_color_format(void) {
    return (ColorFormat) {
        .red_size = mode_info.RedMaskSize,
        .green_size = mode_info.GreenMaskSize,
        .blue_size = mode_info.BlueMaskSize,
        .red_pos = mode_info.RedFieldPosition,
        .green_pos = mode_info.GreenFieldPosition,
        .blue_pos = mode_info.BlueFieldPosition
    };
}

uint32_t (extract_channel)(uint32_t color, uint8_t pos, uint8_t size) {
    return (color >> pos) & ((1U << size) - 1);
}

uint32_t (compose_color)(uint32_t r, uint32_t g, uint32_t b, const ColorFormat* fmt) {
    return (r << fmt->red_pos) | (g << fmt->green_pos) | (b << fmt->blue_pos);
}

int (parse_color)(uint32_t color, uint32_t *new_color) {
    if (mode_info.BitsPerPixel == 32) {
        *new_color = color;
    } else {
        *new_color = color & ((1ULL << mode_info.BitsPerPixel) - 1);
    }
    return 0;
}

uint32_t (direct_mode)(int i, int j, uint8_t step, uint32_t base_color) {
    ColorFormat fmt = get_color_format();

    uint32_t r = (extract_channel(base_color, fmt.red_pos, fmt.red_size) + j * step) % (1 << fmt.red_size);
    uint32_t g = (extract_channel(base_color, fmt.green_pos, fmt.green_size) + i * step) % (1 << fmt.green_size);
    uint32_t b = (extract_channel(base_color, fmt.blue_pos, fmt.blue_size) + (i + j) * step) % (1 << fmt.blue_size);

    return compose_color(r, g, b, &fmt);
}

uint32_t (indexed_mode)(int i, int j, uint8_t step, uint32_t first, uint8_t no_rectangles) {
    return (first + (i * no_rectangles + j) * step) % (1 << mode_info.BitsPerPixel);
}
