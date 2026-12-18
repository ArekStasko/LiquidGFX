idf_component_register(
        SRCS "LiquidGFX.c"

        INCLUDE_DIRS "."

        PRIV_REQUIRES
        LiquidGFX
        esp_lcd
        esp_driver_spi
        esp_driver_gpio
        freertos
        heap
        esp_psram
        esp_timer
)
