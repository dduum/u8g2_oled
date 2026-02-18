idf_component_register(SRCS "ssd1306_oled/bsp_ssd1306_oled.c"
                    INCLUDE_DIRS "ssd1306_oled"
                    REQUIRES esp_lcd esp_driver_i2c)
