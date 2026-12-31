#include <stdio.h>
#include <stdlib.h>
#include "LiquidGFX.h"

typedef struct
{
    int y_min;
    int y_max;

    float x;
    float inverse_slope;
} lgfx_edge_t;

int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x < y) - (x > y);
}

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

void lgfx_fill_circle_shape(
    lgfx_surface_t *surface,
    lgfx_point_t center,
    lgfx_color_t color
)
{

}

void lgfx_fill_shape(
    lgfx_surface_t *surface,
    lgfx_points_t points,
    lgfx_color_t color
)
{
    if (!validate_parameters(surface))
        return;

    if (points.points == NULL || points.size < 3)
        return;

    int max_y = points.points[0].y;
    int min_y = points.points[0].y;

    for (size_t i = 1; i < points.size; i++)
    {
        if (points.points[i].y > max_y)
            max_y = points.points[i].y;

        if (points.points[i].y < min_y)
            min_y = points.points[i].y;
    }

    int start_y = min_y < 0 ? 0 : min_y;

    int end_y = max_y > surface->height
        ? surface->height
        : max_y;

    if (start_y >= end_y)
        return;

    if (points.size > SIZE_MAX / sizeof(float))
        return;

    float *intersections = malloc(
        points.size * sizeof(float)
    );

    if (intersections == NULL)
        return;

    for (int y = start_y; y < end_y; y++)
    {
        size_t intersection_count = 0;

        for (size_t i = 0; i < points.size; i++)
        {
            size_t next = (i + 1 == points.size)
                ? 0
                : i + 1;

            lgfx_point_t a = points.points[i];
            lgfx_point_t b = points.points[next];

            if (a.y == b.y)
                continue;

            int edge_min_y = a.y < b.y ? a.y : b.y;
            int edge_max_y = a.y > b.y ? a.y : b.y;

            if (y < edge_min_y || y >= edge_max_y)
                continue;

            float dx = (float)b.x - (float)a.x;
            float dy = (float)b.y - (float)a.y;

            float intersection_x =
                a.x + ((float)y - a.y) * dx / dy;

            intersections[intersection_count++] =
                intersection_x;
        }

		qsort(intersections, intersection_count, sizeof(float), cmp_int);
        for (size_t i = 0; i + 1 < intersection_count; i += 2)
          lgfx_draw_line(surface, intersections[i], y, intersections[i+1], y, color);

    }

    free(intersections);
}

void lgfx_draw_shape(
    lgfx_surface_t *surface,
    lgfx_points_t points,
    lgfx_color_t color,
    bool fill
)
{
	if (validate_parameters(surface) == false)
        return;

	for(size_t i = 0; i < points.size; i++)
    {
          lgfx_point_t current = points.points[i];
          lgfx_point_t dest;

          if(i+1 == points.size)
            dest = points.points[0];

          if(i+1 != points.size)
            dest = points.points[i+1];

		  lgfx_draw_line(surface, current.x, current.y, dest.x, dest.y, color);
    }

    if(fill)
      lgfx_fill_shape(surface, points, color);
}

static void draw_circle_points(
    lgfx_surface_t *surface,
    int cx,
    int cy,
    int x,
    int y,
    lgfx_color_t color
)
{
    lgfx_surface_set_pixel(surface, cx + x, cy + y, color);
    lgfx_surface_set_pixel(surface, cx - x, cy + y, color);
    lgfx_surface_set_pixel(surface, cx + x, cy - y, color);
    lgfx_surface_set_pixel(surface, cx - x, cy - y, color);

    lgfx_surface_set_pixel(surface, cx + y, cy + x, color);
    lgfx_surface_set_pixel(surface, cx - y, cy + x, color);
    lgfx_surface_set_pixel(surface, cx + y, cy - x, color);
    lgfx_surface_set_pixel(surface, cx - y, cy - x, color);
}

void lgfx_draw_circle(
    lgfx_surface_t *surface,
    lgfx_point_t center,
    int radius,
    lgfx_color_t color,
    bool fill
)
{
  	if (radius < 0)
    	return;

	if (validate_parameters(surface) == false)
        return;

    int x = 0;
    int y = radius;
    int d = 1 - radius;

    while (x <= y)
    {
	  draw_circle_points(
    	surface,
    	center.x,
    	center.y,
    	x,
    	y,
    	color
	  );

      x += 1;
      if(d < 0)
      {
        d = d+2*x+1;
        continue;
      }

      if(d >= 0)
      {
        y = y-1;
        d = d+2*(x-y)+1;
      }
    }

    if(fill)
		lgfx_fill_circle_shape(surface, center, color);
}