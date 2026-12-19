
#include "LiquidGFX.h"

lgfx_color_t lgfx_rgb565(uint8_t r, uint8_t g, uint8_t b)
{
    uint16_t red = (r >> 3) << 11;
    uint16_t green = (g >> 2) << 5;
    uint16_t blue = b >> 3;

    return red | green | blue;
}