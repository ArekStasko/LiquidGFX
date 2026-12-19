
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

bool lgfx_surface_set_pixel(
    lgfx_surface_t *surface,
    int x,
    int y,
    lgfx_color_t color
)
{

}