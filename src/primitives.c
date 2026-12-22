#include <stdio.h>
#include <stdlib.h>
#include "LiquidGFX.h"


void lgfx_draw_line(
    lgfx_surface_t *surface,
    int x0,
    int y0,
    int x1,
    int y1,
    lgfx_color_t color
)
{
    if (surface == NULL || surface->pixels == NULL)
        return;

    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);

    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;

    int err = dx - dy;

    while (true)
    {
        lgfx_surface_set_pixel(surface, x0, y0, color);

        if(x0 == x1 && y0 == y1)
          break;

        const int e2 = 2 * err;

        if (e2 >= -dy)
        {
           err -= dy;
           x0 += sx;
        }

        if (e2 <= dx)
        {
          err += dx;
          y0 += sy;
        }
    }
}