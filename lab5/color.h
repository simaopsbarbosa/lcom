#ifndef COLOR_H
#define COLOR_H

#include <stdint.h>
#include <lcom/vbe.h>

typedef struct {
    uint8_t red_size, green_size, blue_size;
    uint8_t red_pos, green_pos, blue_pos;
} ColorFormat;

ColorFormat (get_color_format)(void);

uint32_t (extract_channel)(uint32_t color, uint8_t pos, uint8_t size);

uint32_t (compose_color)(uint32_t r, uint32_t g, uint32_t b, const ColorFormat* fmt);

int (parse_color)(uint32_t color, uint32_t *new_color);

uint32_t (indexed_mode)(int i, int j, uint8_t step, uint32_t first, uint8_t no_rectangles);

uint32_t (direct_mode)(int i, int j, uint8_t step, uint32_t base_color);

#endif // COLOR_H
