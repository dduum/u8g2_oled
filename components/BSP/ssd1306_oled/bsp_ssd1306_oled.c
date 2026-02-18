#include "bsp_ssd1306_oled.h"
#include "freertos/FreeRTOS.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_log.h"
#include "driver/i2c_master.h"
#include "esp_lcd_panel_vendor.h"

static const char *TAG = "bsp_ssd1306";

#define I2C_BUS_PORT  0

#define EXAMPLE_LCD_PIXEL_CLOCK_HZ    (400 * 1000)
#define EXAMPLE_PIN_NUM_SDA           41
#define EXAMPLE_PIN_NUM_SCL           42
#define EXAMPLE_PIN_NUM_RST           -1
#define EXAMPLE_I2C_HW_ADDR           0x3C

#define EXAMPLE_LCD_CMD_BITS           8
#define EXAMPLE_LCD_PARAM_BITS         8

static i2c_master_bus_handle_t g_i2c_bus = NULL;

esp_err_t bsp_ssd1306_init(ssd1306_handle_t *handle)
{
    if (handle == NULL) {
        ESP_LOGE(TAG, "Handle is NULL");
        return ESP_ERR_INVALID_ARG;
    }

    ESP_LOGI(TAG, "Initialize I2C bus");
    if (g_i2c_bus == NULL) {
        i2c_master_bus_config_t bus_config = {
            .clk_source = I2C_CLK_SRC_DEFAULT,
            .glitch_ignore_cnt = 7,
            .i2c_port = I2C_BUS_PORT,
            .sda_io_num = EXAMPLE_PIN_NUM_SDA,
            .scl_io_num = EXAMPLE_PIN_NUM_SCL,
            .flags.enable_internal_pullup = true,
        };
        ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &g_i2c_bus));
    }

    ESP_LOGI(TAG, "Install panel IO");
    esp_lcd_panel_io_handle_t io_handle = NULL;
    esp_lcd_panel_io_i2c_config_t io_config = {
        .dev_addr = EXAMPLE_I2C_HW_ADDR,
        .scl_speed_hz = EXAMPLE_LCD_PIXEL_CLOCK_HZ,
        .control_phase_bytes = 1,
        .lcd_cmd_bits = EXAMPLE_LCD_CMD_BITS,
        .lcd_param_bits = EXAMPLE_LCD_CMD_BITS,
        .dc_bit_offset = 6,
    };
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(g_i2c_bus, &io_config, &io_handle));

    ESP_LOGI(TAG, "Install SSD1306 panel driver");
    esp_lcd_panel_handle_t panel_handle = NULL;
    esp_lcd_panel_dev_config_t panel_config = {
        .bits_per_pixel = 1,
        .reset_gpio_num = EXAMPLE_PIN_NUM_RST,
    };

    esp_lcd_panel_ssd1306_config_t ssd1306_config = {
        .height = SSD1306_HEIGHT,
    };
    panel_config.vendor_config = &ssd1306_config;
    ESP_ERROR_CHECK(esp_lcd_new_panel_ssd1306(io_handle, &panel_config, &panel_handle));

    ESP_ERROR_CHECK(esp_lcd_panel_reset(panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_init(panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel_handle, true));

    handle->panel_handle = panel_handle;
    memset(handle->buffer, 0, SSD1306_BUFFER_SIZE);

    ESP_LOGI(TAG, "SSD1306 initialized successfully");
    return ESP_OK;
}

void bsp_ssd1306_clear(ssd1306_handle_t *handle)
{
    if (handle == NULL) return;
    memset(handle->buffer, 0, SSD1306_BUFFER_SIZE);
}

void bsp_ssd1306_update(ssd1306_handle_t *handle)
{
    if (handle == NULL || handle->panel_handle == NULL) return;
    esp_lcd_panel_draw_bitmap(handle->panel_handle, 0, 0, SSD1306_WIDTH, SSD1306_HEIGHT, handle->buffer);
}

void bsp_ssd1306_draw_pixel(ssd1306_handle_t *handle, int16_t x, int16_t y, bool color)
{
    if (handle == NULL) return;
    if (x < 0 || x >= SSD1306_WIDTH || y < 0 || y >= SSD1306_HEIGHT) return;

    uint16_t page = y / 8;
    uint16_t bit = y % 8;
    uint16_t index = page * SSD1306_WIDTH + x;

    if (color) {
        handle->buffer[index] |= (1 << bit);
    } else {
        handle->buffer[index] &= ~(1 << bit);
    }
}

void bsp_ssd1306_draw_line(ssd1306_handle_t *handle, int16_t x0, int16_t y0, int16_t x1, int16_t y1, bool color)
{
    if (handle == NULL) return;

    int16_t dx = abs(x1 - x0);
    int16_t sx = x0 < x1 ? 1 : -1;
    int16_t dy = -abs(y1 - y0);
    int16_t sy = y0 < y1 ? 1 : -1;
    int16_t err = dx + dy;

    while (true) {
        bsp_ssd1306_draw_pixel(handle, x0, y0, color);
        if (x0 == x1 && y0 == y1) break;
        int16_t e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y0 += sy;
        }
    }
}

void bsp_ssd1306_draw_rect(ssd1306_handle_t *handle, int16_t x, int16_t y, int16_t w, int16_t h, bool color)
{
    if (handle == NULL) return;

    bsp_ssd1306_draw_line(handle, x, y, x + w - 1, y, color);
    bsp_ssd1306_draw_line(handle, x + w - 1, y, x + w - 1, y + h - 1, color);
    bsp_ssd1306_draw_line(handle, x + w - 1, y + h - 1, x, y + h - 1, color);
    bsp_ssd1306_draw_line(handle, x, y + h - 1, x, y, color);
}

void bsp_ssd1306_fill_rect(ssd1306_handle_t *handle, int16_t x, int16_t y, int16_t w, int16_t h, bool color)
{
    if (handle == NULL) return;

    for (int16_t i = x; i < x + w; i++) {
        for (int16_t j = y; j < y + h; j++) {
            bsp_ssd1306_draw_pixel(handle, i, j, color);
        }
    }
}
