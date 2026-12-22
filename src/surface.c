
#include "LiquidGFX.h"

bool lgfx_surface_init(
    lgfx_surface_t *surface,
    uint16_t width,
    uint16_t height,
    uint16_t stride,
    lgfx_color_t *pixels,
    size_t pixel_capacity
)
{
    if(surface == NULL || pixels == NULL) return false;
    if(width == 0 || height == 0 || stride == 0) return false;
    if(stride < width) return false;

    size_t pixel_size = (size_t)stride * height;
    if(pixel_capacity < pixel_size) return false;

    lgfx_surface_t new_surface = {
        .width = width,
        .height = height,
        .stride = stride,
        .pixels = pixels,
      };

    *surface = new_surface;
    return true;
}

bool validate_surface_params(
    lgfx_surface_t *surface,
    int x,
    int y
)
{
  	if(surface == NULL || surface->pixels == NULL) return false;
    if(x < 0 || y < 0) return false;
	if(x >= surface->width || y >= surface->height) return false;
    return true;
}

bool lgfx_surface_set_pixel(
    lgfx_surface_t *surface,
    int x,
    int y,
    lgfx_color_t color
)
{
	bool validation_result = validate_surface_params(surface, x, y);

    size_t index = (size_t)y * surface->stride + x;
    surface->pixels[index] = color;
    return true;
}

void lgfx_surface_clear(
    lgfx_surface_t *surface,
    lgfx_color_t color
)
{
    if (surface == NULL || surface->pixels == NULL)
        return;

    for (int y = 0; y < surface->height; y++)
    {
        for (int x = 0; x < surface->width; x++)
        {
            size_t index = (size_t)y * surface->stride + x;

            surface->pixels[index] = color;
        }
    }
}

bool lgfx_surface_get_pixel(
    lgfx_surface_t *surface,
    int x,
    int y,
    lgfx_color_t *color
)
{
  bool validation_result = validate_surface_params(surface, x, y);

  size_t index = (size_t)y * surface->stride + x;
  *color = surface->pixels[index];
  return true;
}