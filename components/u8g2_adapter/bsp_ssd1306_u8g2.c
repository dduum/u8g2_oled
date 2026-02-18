#include "bsp_ssd1306_u8g2.h"
#include "esp_log.h"
#include "driver/i2c_master.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "bsp_ssd1306_u8g2";

static ssd1306_u8g2_handle_t *g_u8g2_handle = NULL;
static i2c_master_bus_handle_t g_i2c_bus = NULL;

static uint8_t i2c_tx_buffer[512];
static uint16_t i2c_tx_len = 0;

uint8_t u8x8_byte_hw_i2c(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr)
{
    uint8_t *data;
    
    switch(msg) {
        case U8X8_MSG_BYTE_SEND:
            data = (uint8_t *)arg_ptr;
            for (uint8_t i = 0; i < arg_int; i++) {
                if (i2c_tx_len < sizeof(i2c_tx_buffer)) {
                    i2c_tx_buffer[i2c_tx_len++] = data[i];
                }
            }
            break;
            
        case U8X8_MSG_BYTE_INIT:
            ESP_LOGI(TAG, "I2C byte init");
            break;
            
        case U8X8_MSG_BYTE_SET_DC:
            break;
            
        case U8X8_MSG_BYTE_START_TRANSFER:
            i2c_tx_len = 0;
            break;
            
        case U8X8_MSG_BYTE_END_TRANSFER:
            if (i2c_tx_len > 0) {
                esp_err_t ret = i2c_master_transmit(g_u8g2_handle->i2c_dev, i2c_tx_buffer, i2c_tx_len, -1);
                if (ret != ESP_OK) {
                    ESP_LOGE(TAG, "I2C transmit failed: %s", esp_err_to_name(ret));
                    return 0;
                }
            }
            break;
            
        default:
            return 0;
    }
    return 1;
}

uint8_t u8x8_gpio_and_delay_esp32(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr)
{
    switch(msg) {
        case U8X8_MSG_DELAY_10MICRO:
            esp_rom_delay_us(10);
            break;
            
        case U8X8_MSG_DELAY_100NANO:
            esp_rom_delay_us(1);
            break;
            
        case U8X8_MSG_DELAY_MILLI:
            vTaskDelay(pdMS_TO_TICKS(arg_int));
            break;
            
        case U8X8_MSG_GPIO_I2C_CLOCK:
        case U8X8_MSG_GPIO_I2C_DATA:
            break;
            
        default:
            return 0;
    }
    return 1;
}

esp_err_t bsp_ssd1306_u8g2_init(ssd1306_u8g2_handle_t *handle)
{
    if (handle == NULL) {
        ESP_LOGE(TAG, "Invalid handle");
        return ESP_ERR_INVALID_ARG;
    }

    g_u8g2_handle = handle;

    if (g_i2c_bus == NULL) {
        ESP_LOGI(TAG, "Initialize I2C bus");
        i2c_master_bus_config_t bus_config = {
            .clk_source = I2C_CLK_SRC_DEFAULT,
            .glitch_ignore_cnt = 7,
            .i2c_port = SSD1306_I2C_PORT,
            .sda_io_num = SSD1306_I2C_SDA_PIN,
            .scl_io_num = SSD1306_I2C_SCL_PIN,
            .flags.enable_internal_pullup = true,
        };
        esp_err_t ret = i2c_new_master_bus(&bus_config, &g_i2c_bus);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "Failed to initialize I2C bus: %s", esp_err_to_name(ret));
            return ret;
        }
    }

    handle->i2c_bus = g_i2c_bus;

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = SSD1306_I2C_ADDR,
        .scl_speed_hz = SSD1306_I2C_FREQ,
    };
    esp_err_t ret = i2c_master_bus_add_device(g_i2c_bus, &dev_cfg, &handle->i2c_dev);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to add I2C device: %s", esp_err_to_name(ret));
        return ret;
    }

    u8g2_Setup_ssd1306_i2c_128x32_univision_f(&handle->u8g2, U8G2_R0, u8x8_byte_hw_i2c, u8x8_gpio_and_delay_esp32);
    u8g2_InitDisplay(&handle->u8g2);
    u8g2_SetPowerSave(&handle->u8g2, 0);

    ESP_LOGI(TAG, "SSD1306 U8G2 initialized successfully");
    return ESP_OK;
}

void bsp_ssd1306_u8g2_deinit(ssd1306_u8g2_handle_t *handle)
{
    if (handle == NULL) return;
    
    if (handle->i2c_dev != NULL) {
        i2c_master_bus_rm_device(handle->i2c_dev);
        handle->i2c_dev = NULL;
    }
    
    g_u8g2_handle = NULL;
    
    if (g_i2c_bus != NULL) {
        i2c_del_master_bus(g_i2c_bus);
        g_i2c_bus = NULL;
    }
}

void bsp_ssd1306_u8g2_update(ssd1306_u8g2_handle_t *handle)
{
    if (handle == NULL) return;
    u8g2_SendBuffer(&handle->u8g2);
}
