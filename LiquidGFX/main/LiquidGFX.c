#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#include "LiquidGFX.h"

#include "esp_err.h"
#include "esp_log.h"
#include "esp_heap_caps.h"

#include "driver/gpio.h"
#include "driver/spi_master.h"

#include "esp_lcd_panel_io.h"
#include "esp_lcd_io_spi.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_vendor.h"

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

#define LCD_WIDTH 240
#define LCD_HEIGHT 280
#define FLUSH_LINES 20

#define LCD_HOST SPI2_HOST
#define LCD_SPI_FREQUENCY (4 * 1000 * 1000)

#define PIN_MOSI GPIO_NUM_9
#define PIN_MISO GPIO_NUM_8
#define PIN_SCLK GPIO_NUM_7

#define PIN_CS GPIO_NUM_1
#define PIN_DC GPIO_NUM_2
#define PIN_RST GPIO_NUM_4

#define LORA_CS GPIO_NUM_41

static const char *TAG = "LiquidGFX";

static bool on_transfer_done(
    esp_lcd_panel_io_handle_t panel_io,
    esp_lcd_panel_io_event_data_t *event_data,
    void *user_ctx
)
{
    (void)panel_io;
    (void)event_data;

    BaseType_t task_woken = pdFALSE;

    SemaphoreHandle_t semaphore =
        (SemaphoreHandle_t)user_ctx;

    xSemaphoreGiveFromISR(semaphore, &task_woken);

    return task_woken == pdTRUE;
}

static void lcd_flush(
    esp_lcd_panel_handle_t panel,
    const lgfx_surface_t *surface,
    SemaphoreHandle_t done
)
{
    size_t buffer_size =
        (size_t)surface->width *
        FLUSH_LINES *
        sizeof(lgfx_color_t);

    uint8_t *dma_buffer = heap_caps_malloc(
        buffer_size,
        MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL
    );

    ESP_ERROR_CHECK(
        dma_buffer ? ESP_OK : ESP_ERR_NO_MEM
    );

    for (int y = 0; y < surface->height; y += FLUSH_LINES)
    {
        int lines = surface->height - y;

        if (lines > FLUSH_LINES)
            lines = FLUSH_LINES;

        size_t destination = 0;

        for (int row = 0; row < lines; row++)
        {
            for (int x = 0; x < surface->width; x++)
            {
                size_t source =
                    (size_t)(y + row) *
                    surface->stride + x;

                lgfx_color_t color =
                    surface->pixels[source];

                dma_buffer[destination++] = color >> 8;
                dma_buffer[destination++] = color & 0xFF;
            }
        }

        ESP_ERROR_CHECK(esp_lcd_panel_draw_bitmap(
            panel,
            0,
            y,
            surface->width,
            y + lines,
            dma_buffer
        ));

        ESP_ERROR_CHECK(
            xSemaphoreTake(
                done,
                pdMS_TO_TICKS(1000)
            ) == pdTRUE
                ? ESP_OK
                : ESP_ERR_TIMEOUT
        );
    }

    free(dma_buffer);
}

static void run_lgfx_test(
    esp_lcd_panel_handle_t panel,
    SemaphoreHandle_t done
)
{
    ESP_LOGI(TAG, "Starting rendering test");

    const size_t pixel_count =
        (size_t)LCD_WIDTH * LCD_HEIGHT;

    lgfx_color_t *pixels = heap_caps_malloc(
        pixel_count * sizeof(lgfx_color_t),
        MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT
    );

    if (pixels == NULL)
    {
        ESP_LOGE(TAG, "Failed to allocate framebuffer");
        return;
    }

    lgfx_surface_t surface;

    if (!lgfx_surface_init(
        &surface,
        LCD_WIDTH,
        LCD_HEIGHT,
        LCD_WIDTH,
        pixels,
        pixel_count
    ))
    {
        ESP_LOGE(TAG, "Failed to initialize surface");

        free(pixels);
        return;
    }

    const lgfx_color_t black =
        lgfx_rgb565(0, 0, 0);

    const lgfx_color_t white =
        lgfx_rgb565(255, 255, 255);

    const lgfx_color_t red =
        lgfx_rgb565(255, 0, 0);

    const lgfx_color_t green =
        lgfx_rgb565(0, 255, 0);

    const lgfx_color_t blue =
        lgfx_rgb565(0, 0, 255);

    const lgfx_color_t yellow =
        lgfx_rgb565(255, 255, 0);


    lgfx_surface_clear(&surface, black);

    lgfx_point_t house_roof[] = {
      {210, 180},
      {70, 180},
      {140, 100},
    };

    lgfx_points_t house_roof_collection = {
      .points = house_roof,
      .size = sizeof(house_roof) / sizeof(house_roof[0]),
    };

    lgfx_point_t house_walls[] = {
      {200, 180},
      {200, 280},
      {80, 280},
      {80, 180},
    };

    lgfx_points_t house_walls_collection = {
      .points = house_walls,
      .size = sizeof(house_walls) / sizeof(house_walls[0]),
    };

    lgfx_point_t house_window2[] = {
      {180, 200},
      {180, 230},
      {160, 230},
      {160, 200},
    };

    lgfx_points_t house_window2_collection = {
      .points = house_window2,
      .size = sizeof(house_window2) / sizeof(house_window2[0]),
    };


    lgfx_point_t house_window1[] = {
      {120, 200},
      {120, 230},
      {100, 230},
      {100, 200},
    };

    lgfx_points_t house_window1_collection = {
      .points = house_window1,
      .size = sizeof(house_window1) / sizeof(house_window1[0]),
    };

    lgfx_point_t house_door[] = {
      {130, 240},
      {130, 280},
      {150, 280},
      {150, 240},
    };

    lgfx_points_t house_door_collection = {
      .points = house_door,
      .size = sizeof(house_door) / sizeof(house_door[0]),
    };

    lgfx_draw_shape(
        &surface, house_walls_collection, blue, true
    );

    lgfx_draw_shape(
        &surface, house_roof_collection, red, true
    );

    lgfx_draw_shape(
        &surface, house_window1_collection, yellow, true
    );

    lgfx_draw_line(
        &surface, 110, 200, 110, 230, black
    );

    lgfx_draw_line(
        &surface, 100, 215, 120, 215, black
    );

    lgfx_draw_shape(
        &surface, house_window2_collection, yellow, true
    );

    lgfx_draw_line(
        &surface, 170, 200, 170, 230, black
    );

    lgfx_draw_line(
        &surface, 160, 215, 180, 215, black
    );

    lgfx_draw_shape(
        &surface, house_door_collection, red, true
    );

    lcd_flush(panel, &surface, done);

    free(pixels);

    ESP_LOGI(TAG, "Rendering completed");
}

void app_main(void)
{
    ESP_LOGI(TAG, "Initializing LiquidGFX");

    SemaphoreHandle_t transfer_done =
        xSemaphoreCreateBinary();

    ESP_ERROR_CHECK(
        transfer_done ? ESP_OK : ESP_ERR_NO_MEM
    );

    ESP_ERROR_CHECK(gpio_set_level(LORA_CS, 1));

    ESP_ERROR_CHECK(gpio_set_direction(
        LORA_CS,
        GPIO_MODE_OUTPUT
    ));

    spi_bus_config_t bus_config = {
        .mosi_io_num = PIN_MOSI,
        .miso_io_num = PIN_MISO,
        .sclk_io_num = PIN_SCLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,

        .max_transfer_sz =
            LCD_WIDTH *
            FLUSH_LINES *
            sizeof(lgfx_color_t)
    };

    ESP_ERROR_CHECK(spi_bus_initialize(
        LCD_HOST,
        &bus_config,
        SPI_DMA_CH_AUTO
    ));

    esp_lcd_panel_io_handle_t io_handle = NULL;

    esp_lcd_panel_io_spi_config_t io_config = {
        .dc_gpio_num = PIN_DC,
        .cs_gpio_num = PIN_CS,
        .pclk_hz = LCD_SPI_FREQUENCY,
        .lcd_cmd_bits = 8,
        .lcd_param_bits = 8,
        .spi_mode = 0,
        .trans_queue_depth = 1,

        .on_color_trans_done = on_transfer_done,
        .user_ctx = transfer_done
    };

    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi(
        (esp_lcd_spi_bus_handle_t)LCD_HOST,
        &io_config,
        &io_handle
    ));

    esp_lcd_panel_handle_t panel_handle = NULL;

    esp_lcd_panel_dev_config_t panel_config = {
        .reset_gpio_num = PIN_RST,
        .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB,
        .bits_per_pixel = 16
    };

    ESP_ERROR_CHECK(esp_lcd_new_panel_st7789(
        io_handle,
        &panel_config,
        &panel_handle
    ));

    ESP_ERROR_CHECK(
        esp_lcd_panel_reset(panel_handle)
    );

    vTaskDelay(pdMS_TO_TICKS(150));

    ESP_ERROR_CHECK(
        esp_lcd_panel_init(panel_handle)
    );

    vTaskDelay(pdMS_TO_TICKS(150));

    ESP_ERROR_CHECK(esp_lcd_panel_swap_xy(
        panel_handle, false
    ));

    ESP_ERROR_CHECK(esp_lcd_panel_mirror(
        panel_handle, false, false
    ));

    ESP_ERROR_CHECK(esp_lcd_panel_set_gap(
        panel_handle, 0, 20
    ));

    ESP_ERROR_CHECK(esp_lcd_panel_invert_color(
        panel_handle, true
    ));

    ESP_ERROR_CHECK(esp_lcd_panel_io_tx_param(
        io_handle,
        0x13,
        NULL,
        0
    ));

    ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(
        panel_handle, true
    ));

    vTaskDelay(pdMS_TO_TICKS(50));

    ESP_LOGI(TAG, "LCD initialized");

    run_lgfx_test(
        panel_handle,
        transfer_done
    );
}