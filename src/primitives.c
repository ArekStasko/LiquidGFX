#include <stdio.h>
#include <stdlib.h>
#include "LiquidGFX.h"

bool validate_parameters(lgfx_surface_t *surface)
{
  if(surface == NULL || surface->pixels == NULL)
    return false;

  return true;
}

void lgfx_draw_line(
    lgfx_surface_t *surface,
    int x0,
    int y0,
    int x1,
    int y1,
    lgfx_color_t color
)
{
    if (validate_parameters(surface) == false)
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

void lgfx_draw_rect(
    lgfx_surface_t *surface,
    int x0,
    int y0,
    int x1,
    int y1,
    lgfx_color_t color
)
{
	if (validate_parameters(surface) == false)
        return;

   	int A_x = x0;
    int A_y = y0;

    int B_x = x1;
    int B_y = y1;

    int Ap_x = x1;
    int Ap_y = y0;

    int Bp_x = x0;
    int Bp_y = y1;

    lgfx_draw_line(surface, A_x, A_y, Ap_x, Ap_y, color);
    lgfx_draw_line(surface, Ap_x, Ap_y, B_x, B_y, color);
    lgfx_draw_line(surface, B_x, B_y, Bp_x, Bp_y, color);
    lgfx_draw_line(surface, Bp_x, Bp_y, A_x, A_y, color);
}