#ifndef __BSP_SSD1306_OLED_H__
#define __BSP_SSD1306_OLED_H__

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#define SSD1306_WIDTH  128
#define SSD1306_HEIGHT 32
#define SSD1306_BUFFER_SIZE (SSD1306_WIDTH * SSD1306_HEIGHT / 8)

typedef struct {
    uint8_t buffer[SSD1306_BUFFER_SIZE];
    void *panel_handle;
} ssd1306_handle_t;

esp_err_t bsp_ssd1306_init(ssd1306_handle_t *handle);

void bsp_ssd1306_clear(ssd1306_handle_t *handle);

void bsp_ssd1306_update(ssd1306_handle_t *handle);

void bsp_ssd1306_draw_pixel(ssd1306_handle_t *handle, int16_t x, int16_t y, bool color);

void bsp_ssd1306_draw_line(ssd1306_handle_t *handle, int16_t x0, int16_t y0, int16_t x1, int16_t y1, bool color);

void bsp_ssd1306_draw_rect(ssd1306_handle_t *handle, int16_t x, int16_t y, int16_t w, int16_t h, bool color);

void bsp_ssd1306_fill_rect(ssd1306_handle_t *handle, int16_t x, int16_t y, int16_t w, int16_t h, bool color);

#endif
