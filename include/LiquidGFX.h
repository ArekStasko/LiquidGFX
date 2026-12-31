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

typedef struct
{
  uint16_t x;
  uint16_t y;
} lgfx_point_t;

typedef struct
{
  lgfx_point_t *points;
  size_t size;
} lgfx_points_t;

lgfx_color_t lgfx_rgb565(
    uint8_t r, uint8_t g, uint8_t b
    );

bool lgfx_surface_init(
    lgfx_surface_t *surface,
    uint16_t width,
    uint16_t height,
    uint16_t stride,
    lgfx_color_t *pixels,
    size_t pixel_capacity
);

void lgfx_surface_clear(
    lgfx_surface_t *surface,
    lgfx_color_t color
);

bool lgfx_surface_set_pixel(
    lgfx_surface_t *surface,
    int x,
    int y,
    lgfx_color_t color
);

void lgfx_draw_line(
    lgfx_surface_t *surface,
    int x0,
    int y0,
    int x1,
    int y1,
    lgfx_color_t color
);

void lgfx_draw_shape(
    lgfx_surface_t *surface,
    lgfx_points_t points,
    lgfx_color_t color,
    bool fill
);

void lgfx_draw_circle(
    lgfx_surface_t *surface,
    lgfx_point_t center,
    int radius,
    lgfx_color_t color,
    bool fill
);

#endif //LIQUIDGFX_H
