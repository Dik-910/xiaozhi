#include <stdio.h>
#include "internet/xiaozhi_wifi.h"
#include "esp_log.h"
#include "button/xiaozhi_button.h"
#include "display/xiaozhi_display.h"

void button_cb(void *button_handle, void *user_data)
{
    uint8_t event = (uint8_t)user_data;
    if (event == 1)
    {
        // 前面的按键被单击了
        ESP_LOGI("button", "front button single click");
    }

    if (event == 2)
    {
        // 后面的按键被单击了
        ESP_LOGI("button", "back button single click");
    }

    if (event == 3)
    {
        // 后面的按键被长按了
        ESP_LOGI("button", "back button long press start");
        xiaozhi_wifi_reset();
    }
}

void app_main(void)
{
    xiaozhi_display_init();
    xiaozhi_button_init();
    xiaozhi_button_front_register_cb(BUTTON_SINGLE_CLICK, button_cb, (void *)1);
    xiaozhi_button_back_register_cb(BUTTON_SINGLE_CLICK, button_cb, (void *)2);
    xiaozhi_button_back_register_cb(BUTTON_LONG_PRESS_START, button_cb, (void *)3);

    xiaozhi_wifi_init();
    xiaozhi_display_delete_qrcode();

    xiaozhi_display_test();
}