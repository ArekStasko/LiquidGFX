//
// Created by arekstasko on 12/18/26.
//

#ifndef LIQUIDGFX_H
#define LIQUIDGFX_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef uint16_t lgfx_color_t;

typedef struct
{
    uint16_t width;
    uint16_t height;
    uint16_t stride;
    lgfx_color_t *pixels;
} lgfx_surface_t;

lgfx_color_t lgfx_rgb565(
    uint8_t r, uint8_t g, uint8_t b
    );

bool lgfx_surface_clear(
    lgfx_surface_t *surface,
    lgfx_color_t color
);


#endif //LIQUIDGFX_H
