#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

enum{LO, HI};

void configure_gpio_pin(uint8_t pin_num)// think about scope of pin_num
{
    gpio_config_t phil =
    {
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask = 1ULL <<pin_num,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&phil);

}

void app_main(void)
{
    uint8_t pin = 5;
    configure_gpio_pin(pin);

    while(1)
    {
        gpio_set_level(pin, HI);
        vTaskDelay(500 / portTICK_PERIOD_MS);
        gpio_set_level(pin, LO);
        vTaskDelay(500 / portTICK_PERIOD_MS);
    }
}
