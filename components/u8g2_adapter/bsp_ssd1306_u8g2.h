#ifndef __BSP_SSD1306_U8G2_H__
#define __BSP_SSD1306_U8G2_H__

#include "u8g2.h"
#include "esp_err.h"
#include "driver/i2c_master.h"

#define SSD1306_I2C_ADDR    0x3C
#define SSD1306_I2C_FREQ    400000
#define SSD1306_I2C_SDA_PIN  41
#define SSD1306_I2C_SCL_PIN  42
#define SSD1306_I2C_PORT     0

typedef struct {
    u8g2_t u8g2;
    i2c_master_bus_handle_t i2c_bus;
    i2c_master_dev_handle_t i2c_dev;
} ssd1306_u8g2_handle_t;

uint8_t u8x8_byte_hw_i2c(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr);

uint8_t u8x8_gpio_and_delay_esp32(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr);

esp_err_t bsp_ssd1306_u8g2_init(ssd1306_u8g2_handle_t *handle);

void bsp_ssd1306_u8g2_deinit(ssd1306_u8g2_handle_t *handle);

void bsp_ssd1306_u8g2_update(ssd1306_u8g2_handle_t *handle);

#endif
