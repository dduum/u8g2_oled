#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "bsp_ssd1306_u8g2.h"
#include "u8g2.h"

static const char *TAG = "main";

extern const uint8_t icons_light[][32*32];
extern const uint8_t icons[][32*32];
extern const uint8_t chinese_12_12[][24];

void app_main(void)
{
    ESP_LOGI(TAG, "Initialize SSD1306 U8G2");
    ssd1306_u8g2_handle_t oled_handle;
    ESP_ERROR_CHECK(bsp_ssd1306_u8g2_init(&oled_handle));

    ESP_LOGI(TAG, "Draw test patterns with U8G2");
    
    u8g2_t *u8g2 = &oled_handle.u8g2;
    /* 方式一 */
    u8g2_ClearBuffer(u8g2);
    u8g2_DrawXBM(u8g2, 30, 5, 12, 12, chinese_12_12[0]);
    u8g2_DrawXBM(u8g2, 30+12, 5, 12, 12, chinese_12_12[1]);
    u8g2_DrawXBM(u8g2, 30+24, 5, 12, 12, chinese_12_12[2]);
    u8g2_SendBuffer(u8g2);
    /* 方式二 */
    // u8g2_ClearBuffer(u8g2);
    // u8g2_SetFont(u8g2, u8g2_font_unifont_t_chinese1);
    // u8g2_DrawUTF8(u8g2, 12, 12, "你好");
    // u8g2_SendBuffer(u8g2);

    ESP_LOGI(TAG, "Draw bmp picture1");

    vTaskDelay(pdMS_TO_TICKS(2000));

    u8g2_ClearBuffer(u8g2);
    u8g2_DrawXBMP(u8g2, 30, 0, 32, 32, icons_light[1]);
    u8g2_SendBuffer(u8g2);
    ESP_LOGI(TAG, "Draw bmp picture2");

    vTaskDelay(pdMS_TO_TICKS(2000));
    
    u8g2_ClearBuffer(u8g2);
    u8g2_DrawLine(u8g2, 0, 0, 127, 31);
    u8g2_DrawLine(u8g2, 127, 0, 0, 31);
    u8g2_SendBuffer(u8g2);
    ESP_LOGI(TAG, "Draw lines");

    vTaskDelay(pdMS_TO_TICKS(2000));

    u8g2_ClearBuffer(u8g2);
    u8g2_DrawFrame(u8g2, 10, 5, 50, 20);
    u8g2_DrawBox(u8g2, 70, 5, 40, 20);
    u8g2_SendBuffer(u8g2);
    ESP_LOGI(TAG, "Draw rectangles");

    vTaskDelay(pdMS_TO_TICKS(2000));

    u8g2_ClearBuffer(u8g2);
    u8g2_DrawCircle(u8g2, 64, 16, 10, U8G2_DRAW_ALL);
    u8g2_SendBuffer(u8g2);
    ESP_LOGI(TAG, "Draw circle");

    vTaskDelay(pdMS_TO_TICKS(2000));

    u8g2_ClearBuffer(u8g2);
    u8g2_DrawTriangle(u8g2, 64, 2, 2, 30, 126, 30);
    u8g2_SendBuffer(u8g2);
    ESP_LOGI(TAG, "Draw triangle");

    vTaskDelay(pdMS_TO_TICKS(2000));

    u8g2_ClearBuffer(u8g2);
    u8g2_SetFont(u8g2, u8g2_font_ncenB12_tf);
    u8g2_DrawStr(u8g2, 0, 10, "Hello U8G2!");
    u8g2_DrawStr(u8g2, 0, 25, "128x32 OLED");
    u8g2_SendBuffer(u8g2);
    ESP_LOGI(TAG, "Draw text");

    ESP_LOGI(TAG, "Test completed");
    
    while(1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
